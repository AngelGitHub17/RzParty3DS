#include "partage.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define ABSENT 9000                     // sans nouvelle d'une console aussi longtemps, un bot joue à sa place ; elle la reprend en revenant
enum { T_ETAT = 0xA1, T_INVITE, T_ADIEU };
enum { A_JOUE, A_PRET, A_TABLE, A_TEXTE, A_ECRIT, A_ENCRE };
typedef struct { uint8_t type, proto; uint16_t seq; uint8_t part, nPar; uint16_t taille; } Tete;
typedef struct { uint16_t fait[NOEUDS]; uint8_t noeuds[MAXJ], enPartie, complet; } Suivi;
typedef struct { Suivi s; Partie p; } Etat;
typedef struct { uint8_t type, proto; uint8_t nb, pad; uint32_t session; char nom[NOM_MAX * 4]; Avatar av; Act a[FILE_ACT]; } Msg;

// Compression : l'état est surtout fait de zéros. 0-127 : n + 1 octets tels quels ; 128-255 : n - 125 zéros.
int serre(const uint8_t *s, int n, uint8_t *d, int max) {
	int o = 0, i = 0;
	while (i < n) {
		int z = 0; while (i + z < n && !s[i + z] && z < 130) z++;
		if (z >= 3) { if (o >= max) return -1; d[o++] = z + 125; i += z; continue; }
		int l = 0; while (i + l < n && l < 128 && !(i + l + 2 < n && !s[i + l] && !s[i + l + 1] && !s[i + l + 2])) l++;
		if (o + l + 1 > max) return -1;
		d[o++] = l - 1; memcpy(d + o, s + i, l); o += l; i += l;
	}
	return o;
}
int desserre(const uint8_t *s, int n, uint8_t *d, int max) {
	int o = 0, i = 0;
	while (i < n) { int c = s[i++], l = c < 128 ? c + 1 : c - 125; if (o + l > max || (c < 128 && i + l > n)) return -1; if (c < 128) { memcpy(d + o, s + i, l); i += l; } else memset(d + o, 0, l); o += l; }
	return o;
}
static void commun(Partage *g, Partie *P, const char *nom, Avatar av, int profil, void (*envoie)(int, const void *, int)) {
	memset(g, 0, sizeof *g); g->P = P; g->actif = true; g->envoie = envoie; g->av = av; g->profil = profil; snprintf(g->nom, sizeof g->nom, "%s", nom);
}
void partageHote(Partage *g, Partie *P, const char *nom, Avatar av, int profil, void (*envoie)(int, const void *, int)) {
	commun(g, P, nom, av, profil, envoie); g->hote = true; g->noeud = 1; P->n = 0; P->reseau = HOTE; P->moi = 0; partieAjoute(P, nom, av, false, 0, profil); g->noeuds[0] = 1;
}
void partageInvite(Partage *g, Partie *P, int noeud, uint32_t session, const char *nom, Avatar av, int profil, void (*envoie)(int, const void *, int)) {
	commun(g, P, nom, av, profil, envoie); g->noeud = noeud; g->session = session; P->n = 0; P->reseau = INVITE; P->moi = -1; g->presse = true;
}
void partageArrete(Partage *g) { if (!g->actif) return; g->actif = false; g->P->reseau = SEUL; g->P->moi = -1; g->P->n = 0; }
static int joueurDe(const Partage *g, int noeud) { for (int i = 0; i < g->P->n; i++) if (g->noeuds[i] == noeud) return i; return -1; }

// ───────────── Hôte ─────────────
static void enleve(Partage *g, int i) { partieRetire(g->P, i); for (int k = i; k < MAXJ - 1; k++) g->noeuds[k] = g->noeuds[k + 1]; g->noeuds[MAXJ - 1] = 0; g->P->moi = joueurDe(g, 1); g->presse = true; }
static void envoieEtat(Partage *g) {
	static Etat e; static uint8_t z[8 * PAQUET]; Partie *p = &e.p; Mini *m = &p->m;
	memset(&e, 0, sizeof e); memcpy(e.s.fait, g->fait, sizeof g->fait); memcpy(e.s.noeuds, g->noeuds, sizeof g->noeuds); e.s.enPartie = g->enPartie; *p = *g->P;
	p->alea = 0; memset(p->pl.trace, 0, sizeof p->pl.trace); if (p->etape == ET_JEU || p->mode != MO_PLATEAU) memset(&p->pl, 0, sizeof p->pl); if (p->etape == ET_JEU || p->etape == ET_REGLES || p->etape == ET_DECOMPTE) memset(&p->x, 0, sizeof p->x); memset(p->tb.botA, 0, sizeof p->tb.botA); memset(p->tb.botV, 0, sizeof p->tb.botV); memset(m->botA, 0, sizeof m->botA); memset(m->botV, 0, sizeof m->botV); for (int i = 0; i < MAXTAUPES; i++) memset(m->taupes[i].tape, 0, sizeof m->taupes[i].tape);
	int n = serre((uint8_t *)&e, sizeof e, z, sizeof z); if (n < 0) return;
	uint8_t b[PAQUET]; int util = PAQUET - sizeof(Tete), nPar = (n + util - 1) / util; g->seq++;
	for (int k = 0; k < nPar; k++) { int l = n - k * util; if (l > util) l = util; Tete t = {T_ETAT, PROTO, g->seq, k, nPar, l}; memcpy(b, &t, sizeof t); memcpy(b + sizeof t, z + k * util, l); g->envoie(TOUS, b, sizeof t + l); }
	g->dernierEnvoi = g->ms; g->presse = false;
}
static void revient(Partage *g, int i) { Partie *P = g->P; if (!P->j[i].bot) return; P->j[i].bot = false; P->nHum = 0; for (int k = 0; k < P->n; k++) if (P->participe[k] && !P->j[k].bot) P->humains[P->nHum++] = k; g->presse = true; }
static void recoitInvite(Partage *g, int de, const Msg *q, int n) {
	Partie *P = g->P; if (n < (int)offsetof(Msg, a) || de < 2 || de >= NOEUDS || q->nb > FILE_ACT || n < (int)(offsetof(Msg, a) + q->nb * sizeof(Act))) return;
	g->vu[de] = g->ms; if (g->sessions[de] != q->session) { int i = joueurDe(g, de); if (i >= 0) partageParti(g, de); g->sessions[de] = q->session; g->fait[de] = 0; }
	int i = joueurDe(g, de);
	if (i < 0) { if (g->enPartie) return;
		if (P->n >= MAXJ) { int b = -1; for (int k = 0; k < P->n; k++) if (P->j[k].bot) b = k; if (b < 0) return; enleve(g, b); }        // un bot laisse sa place
		char nom[NOM_MAX * 4]; memcpy(nom, q->nom, sizeof nom); nom[sizeof nom - 1] = 0; Avatar a = q->av; a.corps %= NB_COULEURS; a.accent %= NB_COULEURS; a.forme %= NB_FORMES; a.yeux %= NB_YEUX; a.bouche %= NB_BOUCHES; a.chapeau %= NB_CHAPEAUX; a.extra %= NB_EXTRAS; a.motif %= NB_MOTIFS;
		i = P->n; partieAjoute(P, nom[0] ? nom : "Joueur", a, false, 0, -1); g->noeuds[i] = de; g->presse = true; return; }
	revient(g, i); Mini *m = &P->m;
	for (int k = 0; k < q->nb; k++) { const Act *a = &q->a[k]; if ((uint16_t)(g->fait[de] + 1) != a->num) continue;
		g->fait[de] = a->num; g->presse = true; if (!g->enPartie || a->manche != (uint8_t)P->manche) continue;
		if (a->genre == A_TABLE) { if (P->etape == ET_TABLE && a->tour == (uint8_t)P->tb.pas) tableJoue(P, i, a->v); continue; }
		if (a->genre == A_TEXTE) { if (a->v >= 0 && a->v + 4 <= (int)sizeof g->texte[i]) { if (!a->v) memset(g->texte[i], 0, sizeof g->texte[i]); memcpy(g->texte[i] + a->v, &a->t, 4); } continue; } if (a->genre == A_ECRIT) { g->texte[i][sizeof g->texte[i] - 1] = 0; if (a->tour == (uint8_t)P->tb.pas) tableEcrit(P, i, g->texte[i]); continue; } if (a->genre == A_ENCRE) { if (a->tour == (uint8_t)P->tb.pas) tableEncre(P, i, a->v, a->t); continue; }
		if (a->genre == A_PRET) partiePret(P, i);
		else if (a->tour == (uint8_t)m->tour && a->index == (uint8_t)m->index[i]) partieJoueA(P, i, a->v, a->t); }
}
void partageParti(Partage *g, int noeud) {
	int i = joueurDe(g, noeud); if (noeud < 2 || noeud >= NOEUDS) return;
	g->sessions[noeud] = 0; if (i < 0) return;
	if (g->enPartie) { partieDevientBot(g->P, i); g->noeuds[i] = 0; g->presse = true; } else enleve(g, i);
}
void partageLance(Partage *g, uint32_t graine) { partieLance(g->P, graine); g->enPartie = g->presse = true; }
void partageSalon(Partage *g) { g->enPartie = false; g->presse = true; }

// ───────────── Invité ─────────────
static void rejoue(Partage *g) {              // mes actions que l'hôte n'a pas encore vues s'appliquent tout de suite chez moi
	Partie *P = g->P; int h = P->moi; if (h < 0) return; Mini *m = &P->m; partieVue(P);
	for (int k = 0; k < g->nFile; k++) { Act *a = &g->file[k]; if (a->manche != (uint8_t)P->manche) continue;
		if (a->genre == A_ENCRE && a->tour == (uint8_t)P->tb.pas) tableEncre(P, h, a->v, a->t); if (a->genre >= A_TABLE) continue; if (a->genre == A_PRET) P->pret[h] = true; else if (a->tour == (uint8_t)m->tour && a->index == (uint8_t)m->index[h]) { partieJoueA(P, h, a->v, a->t); partieVue(P); } }
}
static void horloge(Partage *g) {
	Partie *P = g->P; int32_t d = (int32_t)(g->ms + g->dec - P->t); if (d <= 0) return;
	P->t += d; if (P->etape == ET_JEU) P->m.t += d;
}
static void recoitEtat(Partage *g, const uint8_t *d, int n) {
	Tete t; if (n < (int)sizeof t) return; memcpy(&t, d, sizeof t); if (n < (int)sizeof t + t.taille || !t.nPar || t.nPar > 8 || t.part >= t.nPar) return;
	if (g->recu && (int16_t)(t.seq - g->seq) <= 0) return;                                  // déjà vu ou trop vieux
	if (t.seq != g->seqT || !g->nPar) { if (g->nPar && (int16_t)(t.seq - g->seqT) < 0) return; g->seqT = t.seq; g->recus = 0; g->nPar = t.nPar; g->fin = 0; }
	int util = PAQUET - sizeof t; if (t.part * util + t.taille > (int)sizeof g->tampon) return;
	memcpy(g->tampon + t.part * util, d + sizeof t, t.taille); g->recus |= 1 << t.part; if (t.part == t.nPar - 1) g->fin = t.part * util + t.taille;
	if (g->recus != (1 << t.nPar) - 1) return;
	static Etat e; g->nPar = 0; if (desserre(g->tampon, g->fin, (uint8_t *)&e, sizeof e) != (int)sizeof e) return;
	Partie *P = g->P; if (e.p.n < 0 || e.p.n > MAXJ || (unsigned)e.p.m.id >= NB_MG || (unsigned)e.p.mode >= NB_MODES) return;
	bool neuf = !g->recu || e.p.manche != P->manche || e.s.enPartie != g->enPartie; g->recu = true; g->seq = t.seq; g->vu[1] = g->ms; g->enPartie = e.s.enPartie; memcpy(g->noeuds, e.s.noeuds, sizeof g->noeuds);
	uint16_t fait = e.s.fait[g->noeud]; int k = 0; while (k < g->nFile && (int16_t)(g->file[k].num - fait) <= 0) k++;
	g->nFile -= k; memmove(g->file, g->file + k, g->nFile * sizeof(Act));
	*P = e.p; P->reseau = INVITE; P->moi = joueurDe(g, g->noeud); for (int i = 0; i < P->n; i++) P->j[i].profil = i == P->moi ? g->profil : -1;
	int32_t s = P->t - g->ms; if (neuf || s - g->dec > 400 || g->dec - s > 400) g->dec = s; else if (s > g->dec) g->dec = s; else g->dec--;        // le paquet le plus rapide donne la meilleure heure
	horloge(g); rejoue(g);
	if (P->m.id == MG_DEGAINE && P->m.phase == DEG_GO && g->goTour != P->manche * 8 + P->m.tour) { g->goTour = P->manche * 8 + P->m.tour; g->goVu = g->ms; }
}
static void envoieInvite(Partage *g) {
	Msg q; memset(&q, 0, sizeof q); q.type = T_INVITE; q.proto = PROTO; q.nb = g->nFile; q.session = g->session; memcpy(q.nom, g->nom, sizeof q.nom); q.av = g->av; memcpy(q.a, g->file, g->nFile * sizeof(Act));
	g->envoie(1, &q, offsetof(Msg, a) + g->nFile * sizeof(Act)); g->dernierEnvoi = g->ms; g->presse = false;
}
static void ajoute(Partage *g, int genre, int v, int t) {
	if (g->nFile >= FILE_ACT) return;
	Partie *P = g->P; g->file[g->nFile++] = (Act){++g->numero, genre, P->manche, genre >= A_TABLE ? P->tb.pas : P->m.tour, P->moi >= 0 ? P->m.index[P->moi] : 0, v, t}; g->presse = true;
}

// ───────────── Commun ─────────────
void partageJoue(Partage *g, int v) {
	Partie *P = g->P; Mini *m = &P->m; int h = P->moi; if (h >= 0 && P->etape == ET_TABLE) { if (g->hote) { tableJoue(P, h, v); g->presse = true; } else { for (int k = 0; k < g->nFile; k++) if (g->file[k].genre == A_TABLE && g->file[k].tour == (uint8_t)P->tb.pas && g->file[k].v == v) return; ajoute(g, A_TABLE, v, 0); } return; }
	if (h < 0 || P->etape != ET_JEU || !m->joue[h]) return;
	if (g->hote) { partieJoue(P, h, v); partieVue(P); g->presse = true; return; }
	int t = m->id == MG_DEGAINE ? (m->phase == DEG_GO ? (int)(g->ms - g->goVu) : -1) : minuteur(m->id) ? (int)(m->t - m->depart) : m->id == MG_CADEAUX ? (int)(m->t - m->tours[h].nait) : (int)m->t;
	if (m->id == MG_CADEAUX && t < 0) return;
	if (m->id == MG_LABYRINTHE) { if (m->arrive[h] || (m->pas[h] && m->t - m->pas[h] < 75)) return; }
	else if (minuteur(m->id) && (m->phase != CH_COURSE || m->appui[h] >= 0)) return;
	ajoute(g, A_JOUE, v, t); partieJoueA(P, h, v, t); partieVue(P);
}
void partageEcrit(Partage *g, const char *s) {
	Partie *P = g->P; int h = P->moi; if (h < 0 || P->etape != ET_TABLE) return; if (g->hote) { tableEcrit(P, h, s); g->presse = true; return; } char b[TEXTE + 4] = ""; snprintf(b, TEXTE, "%s", s); int n = strlen(b) / 4 + 1; if (g->nFile + n + 1 > FILE_ACT) return;
	for (int k = 0; k < n; k++) { int32_t t; memcpy(&t, b + k * 4, 4); ajoute(g, A_TEXTE, k * 4, t); } ajoute(g, A_ECRIT, 0, 0);
}
void partageEncre(Partage *g, int k, int pts) { Partie *P = g->P; int h = P->moi; if (h < 0 || P->etape != ET_TABLE) return; if (!g->hote) { if (g->nFile >= FILE_ACT) return; ajoute(g, A_ENCRE, k, pts); } tableEncre(P, h, k, pts); g->presse = true; }
void partagePret(Partage *g) {
	Partie *P = g->P; if (P->moi < 0 || P->etape != ET_REGLES || P->pret[P->moi]) return;
	if (g->hote) { partiePret(P, P->moi); g->presse = true; } else { ajoute(g, A_PRET, 0, 0); P->pret[P->moi] = true; }
}
void partageRecoit(Partage *g, int de, const void *d, int n) {
	const uint8_t *o = d; if (!g->actif || n < 2) return;
	if (o[1] != PROTO) { g->refuse = !g->hote; return; }
	if (g->hote && o[0] == T_INVITE) { Msg q; memset(&q, 0, sizeof q); memcpy(&q, d, n < (int)sizeof q ? n : (int)sizeof q); recoitInvite(g, de, &q, n); }
	else if (!g->hote && o[0] == T_ETAT && de == 1) recoitEtat(g, d, n);
	else if (!g->hote && o[0] == T_ADIEU && de == 1) g->ferme = true;
}
void partageMaj(Partage *g, uint32_t dt) {
	if (!g->actif) return;
	Partie *P = g->P; Mini *m = &P->m; g->ms += dt; uint32_t age = g->ms - g->dernierEnvoi;
	if (!g->hote) { if (g->recu) horloge(g); if ((g->presse && age >= 15) || age >= (g->nFile ? 45 : 400)) envoieInvite(g); return; }
	for (int i = P->n - 1; i >= 0; i--) if (g->noeuds[i] > 1 && g->ms - g->vu[g->noeuds[i]] > ABSENT && !P->j[i].bot && g->enPartie) { partieDevientBot(P, i); g->presse = true; }
	partieVue(P); uint32_t s = P->etape == ET_TABLE ? 0x80000000u | (P->tb.pas & 0x7FFF) << 16 | P->tb.rev << 8 | P->tb.chaleur : P->etape | m->phase << 4 | m->tour << 8 | P->manche << 14 | (m->taupeId & 63) << 24 | (uint32_t)(m->mouv & 3) << 30; if (s != g->signe) { g->signe = s; g->presse = true; }
	if ((g->presse && age >= (P->mode == MO_DESSIN && P->etape == ET_TABLE ? 110 : 25)) || age >= (g->enPartie ? P->etape == ET_JEU ? 80 : 160 : 250)) envoieEtat(g);
}
uint32_t partageSilence(const Partage *g) { return g->ms - g->vu[1]; }
void partageAdieu(Partage *g) { uint8_t b[4] = {T_ADIEU, PROTO}; if (g->actif && g->hote) g->envoie(TOUS, b, 4); }
