#include "sansfil.h"
#include <3ds.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#define JEU 0x0F8D4110                  // identifiant radio de RzParty 3DS
#define CANAL 1
static const char CLE[] = "RzParty 3DS - DidiKaria";
typedef struct { char marque[4]; uint8_t proto, nb, enPartie, pad; char nom[NOM_MAX * 4]; } Annonce;
enum { OP_OUVRE, OP_CHERCHE, OP_CREE, OP_REJOINT };
SansFil SF; Partage G;
static Partie *P0; extern Partie P;
static bool ouvert, seul; static Thread fil; static volatile bool finOp; static int op; static Result res;     // seul : la console est réservée au sans-fil local
static udsBindContext lien; static udsNetworkStruct reseau, cible; static udsNetworkScanInfo *vus; static size_t nVus; static udsNetworkStruct vusN[MAXSALONS];
static char monNom[NOM_MAX * 4]; static Avatar monAv; static int monProfil; static uint32_t attente, quand, membres; static Annonce derniere; static int essais;
static void *tampon;

static void annonce(Annonce *a) { memset(a, 0, sizeof *a); memcpy(a->marque, "RZP", 4); a->proto = PROTO; a->nb = P0->n; a->enPartie = G.enPartie; memcpy(a->nom, monNom, sizeof a->nom); }
static void travail(void *x) {            // ces appels bloquent parfois plus d'une seconde : jamais dans la boucle du jeu
	switch (op) {
		case OP_OUVRE: if (R_SUCCEEDED(ndmuInit())) { seul = R_SUCCEEDED(NDMU_EnterExclusiveState(NDM_EXCLUSIVE_STATE_LOCAL_COMMUNICATIONS)); if (seul) NDMU_LockState(); } res = udsInit(0x3000, NULL); break;
		case OP_CHERCHE: vus = NULL; nVus = 0; memset(tampon, 0, 0x4000); res = udsScanBeacons(tampon, 0x4000, &vus, &nVus, JEU, 0, NULL, false); break;
		case OP_CREE: { udsGenerateDefaultNetworkStruct(&reseau, JEU, 0, MAXJ); res = udsCreateNetwork(&reseau, CLE, sizeof CLE, &lien, CANAL, UDS_DEFAULT_RECVBUFSIZE); if (R_SUCCEEDED(res)) { annonce(&derniere); udsSetApplicationData(&derniere, sizeof derniere); } break; }
		case OP_REJOINT: for (int i = 0; i < 4; i++) { res = udsConnectNetwork(&cible, CLE, sizeof CLE, &lien, UDS_BROADCAST_NETWORKNODEID, UDSCONTYPE_Client, CANAL, UDS_DEFAULT_RECVBUFSIZE); if (R_SUCCEEDED(res)) break; svcSleepThread(300000000ll); } break;
	}
	finOp = true;
}
static bool lance(int o) {
	if (!tampon) tampon = memalign(4, 0x4000);
	if (!tampon) return false;
	op = o; finOp = false; s32 pr = 0x30; svcGetThreadPriority(&pr, CUR_THREAD_HANDLE); fil = threadCreate(travail, NULL, 0x6000, pr + 1, -2, false); SF.occupe = fil != NULL; return SF.occupe;
}
static void envoie(int vers, const void *d, int n) { udsSendTo(vers == TOUS ? UDS_BROADCAST_NETWORKNODEID : vers, CANAL, UDS_SENDFLAG_Default, d, n); }      // une trame ratée sera renvoyée : l'état repart sans cesse
static void coupe(void) {
	if (SF.relie) { bool hote = G.hote; if (hote) for (int i = 0; i < 5; i++) { partageAdieu(&G); svcSleepThread(20000000ll); } partageArrete(&G); if (hote) udsDestroyNetwork(); else udsDisconnectNetwork(); udsUnbind(&lien); SF.relie = false; aptSetSleepAllowed(true); }
}
static void ferme(void) {
	coupe(); if (ouvert) udsExit();
	ouvert = false; if (seul) { NDMU_UnlockState(); NDMU_LeaveExclusiveState(); seul = false; } ndmuExit();
}
static void rate(const char *s) { snprintf(SF.erreur, sizeof SF.erreur, "%s", s); SF.veut = V_RIEN; }
static void retient(const char *nom, Avatar av, int profil) { P0 = &P; memset(monNom, 0, sizeof monNom); snprintf(monNom, sizeof monNom, "%s", nom); monAv = av; monProfil = profil; SF.erreur[0] = 0; essais = 0; }
void sfCherche(void) { P0 = &P; SF.veut = V_CHERCHE; SF.nSalons = 0; SF.cherche = false; attente = 0; }
void sfCree(const char *nom, Avatar av, int profil) { retient(nom, av, profil); SF.veut = V_CREE; }
void sfRejoint(int s, const char *nom, Avatar av, int profil) { if (s < 0 || s >= SF.nSalons) return; retient(nom, av, profil); cible = vusN[s]; snprintf(SF.nomHote, sizeof SF.nomHote, "%s", SF.salons[s].nom); SF.veut = V_REJOINT; }
void sfQuitte(void) { SF.veut = V_RIEN; SF.nSalons = 0; if (!SF.occupe) ferme(); }
static void finRecherche(void) {
	SF.nSalons = 0; SF.cherche = true; if (R_FAILED(res)) return;
	for (size_t i = 0; i < nVus && SF.nSalons < MAXSALONS; i++) { Annonce a; size_t n = 0; memset(&a, 0, sizeof a); if (R_FAILED(udsGetNetworkStructApplicationData(&vus[i].network, &a, sizeof a, &n)) || memcmp(a.marque, "RZP", 4)) continue;
		a.nom[sizeof a.nom - 1] = 0; SalonSF *s = &SF.salons[SF.nSalons]; memcpy(s->nom, a.nom, sizeof s->nom); s->nb = a.nb; s->enPartie = a.enPartie; s->proto = a.proto; vusN[SF.nSalons++] = vus[i].network; }
	free(vus); vus = NULL;
}
static void finOperation(void) {
	threadJoin(fil, U64_MAX); threadFree(fil); fil = NULL; SF.occupe = false; char b[140]; bool ok = R_SUCCEEDED(res);
	switch (op) {
		case OP_OUVRE: ouvert = ok; if (!ok) { snprintf(b, sizeof b, "Le sans-fil ne répond pas. Vérifie qu'il est activé dans le menu HOME. (%08lX)", (unsigned long)res); rate(b); ferme(); } break;
		case OP_CHERCHE: finRecherche(); break;
		case OP_CREE: if (ok) { SF.relie = true; membres = 1; partageHote(&G, P0, monNom, monAv, monProfil, envoie); aptSetSleepAllowed(false); } else { snprintf(b, sizeof b, "Impossible d'ouvrir le salon. Réessaie. (%08lX)", (unsigned long)res); rate(b); } break;
		case OP_REJOINT: { udsConnectionStatus s; if (ok) { SF.relie = true; ok = R_SUCCEEDED(udsGetConnectionStatus(&s)) && s.cur_NetworkNodeID > 1; partageInvite(&G, P0, ok ? s.cur_NetworkNodeID : 2, (uint32_t)svcGetSystemTick() | 1, monNom, monAv, monProfil, envoie); aptSetSleepAllowed(false); if (!ok) coupe(); }
			if (!ok) { snprintf(b, sizeof b, "Impossible de rejoindre %s. Rapprochez les consoles et réessayez. (%08lX)", SF.nomHote, (unsigned long)res); rate(b); } break; }
	}
}
void sfMaj(uint32_t ms) {
	if (SF.occupe) { if (!finOp) return; finOperation(); }
	if (SF.veut == V_RIEN) { if (ouvert) ferme(); return; }
	if (!ouvert) { if (!lance(OP_OUVRE)) rate("Mémoire insuffisante."); return; }
	if (!SF.relie) {
		if (SF.veut == V_CREE) lance(OP_CREE); else if (SF.veut == V_REJOINT) lance(OP_REJOINT);
		else if (attente > ms) attente -= ms; else { attente = 700; lance(OP_CHERCHE); }
		return; }
	static uint8_t b[UDS_DATAFRAME_MAXSIZE]; for (int k = 0; k < 24; k++) { size_t n = 0; u16 de = 0; if (R_FAILED(udsPullPacket(&lien, b, sizeof b, &n, &de)) || !n) break; partageRecoit(&G, de, b, n); }
	if ((quand += ms) > 200) { quand = 0; udsConnectionStatus s;
		if (R_SUCCEEDED(udsGetConnectionStatus(&s))) {
			if (G.hote) { for (int i = 2; i <= 16; i++) if (membres >> (i - 1) & 1 && !(s.node_bitmask >> (i - 1) & 1)) partageParti(&G, i); membres = s.node_bitmask | 1; Annonce a; annonce(&a); if (memcmp(&a, &derniere, sizeof a)) { if (a.enPartie != derniere.enPartie) udsSetNewConnectionsBlocked(a.enPartie, true, false); derniere = a; udsSetApplicationData(&a, sizeof a); } }
			else if (s.status == 3 || !(s.node_bitmask & 1)) { coupe(); rate("L'hôte a quitté la partie."); return; } } }
	if (!G.hote && G.ferme) { coupe(); rate("L'hôte a quitté la partie."); return; }
	if (!G.hote && G.refuse) { coupe(); rate("Vos versions de RzParty 3DS sont différentes. Mettez-les à jour."); return; }
	if (!G.hote && partageSilence(&G) > 20000) { coupe(); rate("Plus de nouvelles de l'hôte. Rapprochez les consoles."); return; }
	partageMaj(&G, ms);
}
void sfFin(void) { SF.veut = V_RIEN; if (SF.occupe) finOperation(); ferme(); free(tampon); }
