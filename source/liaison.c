#include "liaison.h"
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <unistd.h>
#ifdef __3DS__
#include <3ds.h>
#include <malloc.h>
#include <mbedtls/ssl.h>
#include <mbedtls/error.h>
#include "racines.h"
static LightLock verrou; static Thread fil; static u32 *memoire; static bool reseau;
#define PREND() LightLock_Lock(&verrou)
#define REND() LightLock_Unlock(&verrou)
static unsigned long long horloge(void) { return osGetTime(); }
static void dors(int ms) { svcSleepThread(ms * 1000000LL); }
static int alea(void *u, unsigned char *b, size_t n) { (void)u; return R_SUCCEEDED(sslcGenerateRandomData(b, n)) ? 0 : -1; }
#else                                        // version PC, pour les tests (sans TLS)
#include <pthread.h>
#include <time.h>
static pthread_mutex_t verrou = PTHREAD_MUTEX_INITIALIZER; static pthread_t fil; static bool lance;
#define PREND() pthread_mutex_lock(&verrou)
#define REND() pthread_mutex_unlock(&verrou)
static unsigned long long horloge(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000ULL + t.tv_nsec / 1000000; }
static void dors(int ms) { usleep(ms * 1000); }
static int alea(void *u, unsigned char *b, size_t n) { (void)u; while (n--) *b++ = rand() >> 7; return 0; }
#endif

typedef struct Msg { struct Msg *s; char t[]; } Msg;
static Msg *entree, *finE, *sortie, *finS; static int nEntree;
static volatile EtatLien etat; static volatile bool arret; static char erreur[120], hote[80], port[8]; static bool tls;
static int fd = -1;
#define MAXMSG (1024 * 1024)

static void ajoute(Msg **d, Msg **f, const char *s, size_t n) { Msg *m = malloc(sizeof *m + n + 1); if (!m) return; m->s = NULL; memcpy(m->t, s, n); m->t[n] = 0; if (*f) (*f)->s = m; else *d = m; *f = m; }
static Msg *retire(Msg **d, Msg **f) { Msg *m = *d; if (m) { *d = m->s; if (!*d) *f = NULL; } return m; }
static void vide(void) { PREND(); Msg *m; while ((m = retire(&entree, &finE))) free(m); while ((m = retire(&sortie, &finS))) free(m); nEntree = 0; REND(); }
static bool rate(const char *s) { if (!arret) { snprintf(erreur, sizeof erreur, "%s", s); etat = L_ERREUR; } return false; }

// ── Octets ── (> 0 : reçus ou envoyés, 0 : rien pour l'instant, < 0 : coupé)
static int brutEnvoie(const void *b, size_t n) { int r = send(fd, b, n, 0); if (r > 0) return r; return r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) ? 0 : -1; }
static int brutRecoit(void *b, size_t n) { int r = recv(fd, b, n, 0); if (r > 0) return r; return r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) ? 0 : -1; }
#ifdef __3DS__
static mbedtls_ssl_context ssl; static mbedtls_ssl_config conf; static mbedtls_x509_crt racines; static bool sslPret;
static int bioE(void *u, const unsigned char *b, size_t n) { (void)u; int r = brutEnvoie(b, n); return r ? r : MBEDTLS_ERR_SSL_WANT_WRITE; }
static int bioR(void *u, unsigned char *b, size_t n) { (void)u; int r = brutRecoit(b, n); return r ? r : MBEDTLS_ERR_SSL_WANT_READ; }
static bool ouvreTls(unsigned long long lim) {
	mbedtls_ssl_init(&ssl); mbedtls_ssl_config_init(&conf); mbedtls_x509_crt_init(&racines); sslPret = true;
	if (mbedtls_x509_crt_parse(&racines, (const unsigned char *)RACINES, sizeof RACINES) < 0) return rate("Certificats illisibles.");
	if (mbedtls_ssl_config_defaults(&conf, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT)) return rate("Liaison chiffrée impossible.");
	mbedtls_ssl_conf_rng(&conf, alea, NULL); mbedtls_ssl_conf_ca_chain(&conf, &racines, NULL);
	mbedtls_ssl_conf_authmode(&conf, MBEDTLS_SSL_VERIFY_OPTIONAL);                       // on juge nous-mêmes le résultat, juste après
	if (mbedtls_ssl_setup(&ssl, &conf) || mbedtls_ssl_set_hostname(&ssl, hote)) return rate("Mémoire insuffisante.");
	mbedtls_ssl_set_bio(&ssl, NULL, bioE, bioR, NULL); int r;
	while ((r = mbedtls_ssl_handshake(&ssl))) { if (arret) return false; if (r != MBEDTLS_ERR_SSL_WANT_READ && r != MBEDTLS_ERR_SSL_WANT_WRITE) { char b[80]; snprintf(b, sizeof b, "Liaison chiffrée refusée (-0x%04X).", (unsigned)-r); return rate(b); } if (horloge() > lim) return rate("Le serveur ne répond pas."); dors(5); }
	// Le nom et la signature doivent être bons. La date est tolérée : l'horloge d'une 3DS est souvent fausse.
	u32 v = mbedtls_ssl_get_verify_result(&ssl) & ~(MBEDTLS_X509_BADCERT_EXPIRED | MBEDTLS_X509_BADCERT_FUTURE);
	return v ? rate("Le certificat du serveur n'est pas valable.") : true;
}
static void fermeTls(void) { if (sslPret) { mbedtls_ssl_free(&ssl); mbedtls_ssl_config_free(&conf); mbedtls_x509_crt_free(&racines); sslPret = false; } }
#endif
static int envoieUn(const void *b, size_t n) {
#ifdef __3DS__
	if (tls) { int r = mbedtls_ssl_write(&ssl, b, n); return r > 0 ? r : r == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE ? 0 : -1; }
#endif
	return brutEnvoie(b, n);
}
static int recoitUn(void *b, size_t n) {
#ifdef __3DS__
	if (tls) { int r = mbedtls_ssl_read(&ssl, b, n); return r > 0 ? r : r == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE ? 0 : -1; }
#endif
	return brutRecoit(b, n);
}
static bool envoieTout(const void *b, size_t n) {
	const char *p = b; unsigned long long lim = horloge() + 8000;
	while (n) { int r = envoieUn(p, n); if (r < 0 || arret) return false; if (!r) { if (horloge() > lim) return false; dors(3); } p += r; n -= r; } return true;
}
static bool trame(int op, const char *s, size_t n) {            // trame WebSocket, masquée comme le demande la norme
	unsigned char *b = malloc(n + 14); if (!b) return false; int k = 0; b[k++] = 0x80 | op;
	if (n < 126) b[k++] = 0x80 | n; else if (n < 65536) { b[k++] = 0x80 | 126; b[k++] = n >> 8; b[k++] = n; } else { free(b); return false; }
	unsigned char m[4]; alea(NULL, m, 4); memcpy(b + k, m, 4); k += 4; for (size_t i = 0; i < n; i++) b[k + i] = s[i] ^ m[i & 3];
	bool ok = envoieTout(b, k + n); free(b); return ok;
}

static bool connecte(unsigned long long lim) {
	struct addrinfo h = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM}, *a = NULL;
	if (getaddrinfo(hote, port, &h, &a) || !a) return rate("Serveur introuvable. La console est-elle connectée à Internet ?");
	fd = socket(AF_INET, SOCK_STREAM, 0); if (fd < 0) { freeaddrinfo(a); return rate("Réseau indisponible."); }
	fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK); struct sockaddr_in ad; memcpy(&ad, a->ai_addr, sizeof ad); freeaddrinfo(a);
	while (connect(fd, (struct sockaddr *)&ad, sizeof ad)) { if (errno == EISCONN) break; if (errno != EINPROGRESS && errno != EALREADY && errno != EAGAIN && errno != EWOULDBLOCK) return rate("Le serveur ne répond pas."); if (arret) return false; if (horloge() > lim) return rate("Le serveur ne répond pas."); dors(20); }
	int un = 1; setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &un, sizeof un); return true;
}
static void paquet(char *s, size_t n) {                         // paquet Engine.IO reçu
	if (!n) return;
	if (s[0] == '2') { trame(1, "3", 1); return; }
	if (s[0] == '0') { trame(1, "40", 2); return; }
	if (s[0] != '4') return;
	if (s[1] == '0') { etat = L_PRET; return; }
	if (s[1] == '1' || s[1] == '4') { rate("Le serveur a fermé la liaison."); return; }
	if (s[1] == '2' || s[1] == '3') { PREND(); if (nEntree < 200) { ajoute(&entree, &finE, s + 1, n - 1); nEntree++; } REND(); }
}
static bool session(void) {
	unsigned long long lim = horloge() + 25000; if (!connecte(lim)) return false;
#ifdef __3DS__
	if (tls && !ouvreTls(lim)) return false;
#endif
	unsigned char cle[16]; char b64[25], req[420]; alea(NULL, cle, 16); static const char A[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	int k = 0; for (int i = 0; i < 16; i += 3) { unsigned v = cle[i] << 16 | (i + 1 < 16 ? cle[i + 1] << 8 : 0) | (i + 2 < 16 ? cle[i + 2] : 0); b64[k++] = A[v >> 18]; b64[k++] = A[v >> 12 & 63]; b64[k++] = i + 1 < 16 ? A[v >> 6 & 63] : '='; b64[k++] = i + 2 < 16 ? A[v & 63] : '='; } b64[24] = 0;
	bool defaut = !strcmp(port, tls ? "443" : "80");
	int n = snprintf(req, sizeof req, "GET /socket.io/?EIO=4&transport=websocket HTTP/1.1\r\nHost: %s%s%s\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: %s\r\nSec-WebSocket-Version: 13\r\nUser-Agent: RzParty3DS\r\n\r\n", hote, defaut ? "" : ":", defaut ? "" : port, b64);
	if (!envoieTout(req, n)) return rate("Le serveur a coupé la liaison.");
	size_t cap = 32768, len = 0; unsigned char *t = malloc(cap); char *msg = NULL; size_t lm = 0; bool entete = true, ok = true; unsigned long long vie = horloge();
	if (!t) return rate("Mémoire insuffisante.");
	while (!arret && ok && etat != L_ERREUR) {
		bool rien = true;
		for (;;) { PREND(); Msg *m = etat == L_PRET ? retire(&sortie, &finS) : NULL; REND(); if (!m) break; ok = trame(1, m->t, strlen(m->t)); free(m); rien = false; if (!ok) break; }
		if (cap - len < 8192) { if (cap >= MAXMSG * 2) { ok = rate("Message trop gros."); break; } unsigned char *q = realloc(t, cap * 2); if (!q) { ok = rate("Mémoire insuffisante."); break; } t = q; cap *= 2; }
		int r = recoitUn(t + len, cap - len - 1); if (r < 0) { ok = false; break; } if (r) { len += r; rien = false; vie = horloge(); }
		if (entete && len) { t[len] = 0; char *f = strstr((char *)t, "\r\n\r\n"); if (f) { if (strncmp((char *)t, "HTTP/1.1 101", 12)) { ok = rate("Ce serveur n'est pas un serveur RzParty."); break; } size_t h = f + 4 - (char *)t; len -= h; memmove(t, t + h, len); entete = false; } }
		size_t o = 0;
		while (!entete && len - o >= 2) {
			unsigned char *q = t + o; int op = q[0] & 15; bool fini = q[0] & 0x80; size_t l = q[1] & 127, h = 2; if (l == 126) { if (len - o < 4) break; l = q[2] << 8 | q[3]; h = 4; } else if (l == 127) { if (len - o < 10) break; l = (size_t)q[6] << 24 | q[7] << 16 | q[8] << 8 | q[9]; h = 10; if (l > MAXMSG) { ok = rate("Message trop gros."); break; } }
			if (len - o < h + l) break;
			if (op == 8) { ok = false; break; }
			if (op == 9) trame(10, (char *)q + h, l);
			else if (op <= 2) { if (lm + l > MAXMSG) { ok = false; break; } char *z = realloc(msg, lm + l + 1); if (!z) { ok = false; break; } msg = z; memcpy(msg + lm, q + h, l); lm += l; msg[lm] = 0; if (fini) { paquet(msg, lm); lm = 0; } }
			o += h + l;
		}
		if (o) { len -= o; memmove(t, t + o, len); }
		if (etat != L_PRET && horloge() > lim) ok = rate("Le serveur ne répond pas.");
		if (horloge() - vie > 25000) ok = rate("Liaison perdue.");
		if (rien) dors(6);
	}
	if (arret) trame(8, "\x03\xe8", 2);
	free(t); free(msg); if (!ok && etat != L_ERREUR) rate("Liaison perdue."); return ok;
}
#ifdef __3DS__
static void travail(void *u)
#else
static void *travail(void *u)
#endif
{
	(void)u; session();
#ifdef __3DS__
	fermeTls();
#endif
	if (fd >= 0) { close(fd); fd = -1; } if (etat != L_ERREUR) etat = L_FERME;
#ifndef __3DS__
	return NULL;
#endif
}

void lieInit(void) {
#ifdef __3DS__
	LightLock_Init(&verrou);
#endif
}
void lieFerme(void) {
	arret = true;
#ifdef __3DS__
	if (fil) { threadJoin(fil, U64_MAX); threadFree(fil); fil = NULL; }
#else
	if (lance) { pthread_join(fil, NULL); lance = false; }
#endif
	arret = false; etat = L_FERME; vide();
}
void lieFin(void) {
	lieFerme();
#ifdef __3DS__
	if (reseau) { socExit(); sslcExit(); free(memoire); reseau = false; }
#endif
}
void lieOuvre(const char *a) {
	lieFerme(); erreur[0] = 0; tls = true;
	if (!strncasecmp(a, "https://", 8)) a += 8; else if (!strncasecmp(a, "http://", 7)) { a += 7; tls = false; }
	size_t n = strcspn(a, ":/"); if (n >= sizeof hote) n = sizeof hote - 1; memcpy(hote, a, n); hote[n] = 0; snprintf(port, sizeof port, "%s", tls ? "443" : "80"); if (a[n] == ':') { int v = atoi(a + n + 1); if (v > 0 && v < 65536) snprintf(port, sizeof port, "%d", v); }
	etat = L_CONNEXION;
#ifdef __3DS__
	if (!reseau) {
		memoire = memalign(0x1000, 0x100000); if (!memoire || R_FAILED(socInit(memoire, 0x100000))) { free(memoire); memoire = NULL; rate("Le Wi-Fi de la console est coupé."); return; }
		if (R_FAILED(sslcInit(0))) { socExit(); free(memoire); memoire = NULL; rate("Liaison chiffrée indisponible."); return; }
		reseau = true; }
	s32 pr = 0x30; svcGetThreadPriority(&pr, CUR_THREAD_HANDLE); fil = threadCreate(travail, NULL, 64 * 1024, pr + 1, -2, false);      // moins prioritaire que l'image : elle ne saccade pas
	if (!fil) rate("Mémoire insuffisante.");
#else
	signed r = pthread_create(&fil, NULL, travail, NULL); lance = !r;
#endif
}
EtatLien lieEtat(void) { return etat; }
const char *lieErreur(void) { return erreur; }
void lieEnvoie(const char *s) { PREND(); ajoute(&sortie, &finS, s, strlen(s)); REND(); }
char *lieRecoit(void) { PREND(); Msg *m = retire(&entree, &finE); if (m) nEntree--; REND(); if (!m) return NULL; char *s = strdup(m->t); free(m); return s; }
void lieTermine(void) { for (int i = 0; i < 40 && etat == L_PRET; i++) { PREND(); bool v = !sortie; REND(); dors(v ? 12 : 10); if (v) break; } }
