#include "ligne.h"
#include "json.h"
#include "liaison.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Ligne LG;
const char *IDS[NB_MG] = {"reflexes", "calcul", "taupes", "chrono", "escalier", "stroop", "gobelets", "tremplin", "labyrinthe", "coupdoeil", "vaetvient", "bandits", "liane", "photo", "ressort", "cadeaux",
	"aiguillages", "alunissage", "artifice", "baguette", "ballons", "bombe", "chamboule", "escargots", "glaces", "haies", "memoire", "mouton", "ombres", "paires", "pas", "penalty", "perles", "piratage", "puzzle", "tresor", "tri", "visage", "zappeur"};
static const char *SENS[4] = {"haut", "droite", "bas", "gauche"}, *GENRES[4] = {"etoile", "rond", "triangle", "carre"};
static const char *PERSOS[NB_PERSOS] = {"equilibre", "agressif", "lent-precis", "glitch"}, *DIFFS[3] = {"facile", "moyen", "difficile"};
static const char *COUL[5] = {"rouge", "bleu", "vert", "jaune", "violet"};
static const char *FORMES[] = {"rond", "grand", "carre", "poire"}, *YEUX[] = {"ronds", "joyeux", "malicieux", "surpris", "endormis", "cils", "etoiles"}, *BOUCHES[] = {"sourire", "rire", "o", "langue", "neutre", "dents", "bisou"},
	*CHAPEAUX[] = {"aucun", "casquette", "couronne", "pointu", "bonnet", "noeud", "feuille", "haut", "chat", "cornes", "helice", "toque", "sorcier", "fleurs", "champignon", "aureole"}, *EXTRAS[] = {"aucun", "lunettes", "echarpe", "moustache", "papillon", "cape", "medaille", "ailes"}, *MOTIFS[] = {"aucun", "ventre", "taches", "rayures"};
uint32_t COULEURS_LIBRES[2 * MAXJ + 2];           // couleurs sur mesure : deux par joueur
static Partie *P; static char serveur[96], place[260], ids[MAXJ][24], moiId[24]; static uint32_t t0, reprise, dernierTap, envoiTap; static int enAttente; static int essais, ordre, manche;
static double ecart, base; static bool cale, placeOk, but; static int signal; static uint32_t goLocal;
enum { K_RIEN, K_PLACE, K_TROUVE, K_PROFIL, K_MAJ, K_SILENCE, K_REPRISE }; static uint8_t attente[64];
static char suite[2400], voulus[1900]; static void composeReglages(char *b, int t); static int genreSuite; static char profilId[40]; static Avatar avRelie; static char nomRelie[NOM_MAX * 4];

// ───────────── Envoi ─────────────
static void envoie(const char *ev, const char *corps, int genre) {
	char b[2400]; int n = ++ordre; attente[n % 64] = genre;
	snprintf(b, sizeof b, corps && *corps ? "42%d[\"%s\",%s]" : "42%d[\"%s\"]", n, ev, corps); lieEnvoie(b);
}
static void entree(const char *c) { char b[800]; snprintf(b, sizeof b, "42[\"game:input\",{\"round\":%d,\"input\":%s}]", P->manche, c); lieEnvoie(b); }
static void identite(char *d, int t, const char *nom, const char *jeton) { char q[160]; jsEchappe(q, sizeof q, jeton && *jeton ? jeton : nom); snprintf(d, t, "\"%s\":%s", jeton && *jeton ? "profileToken" : "name", q); }
static void ecrisCouleur(char *d, int c) { if (c < NB_COULEURS) sprintf(d, "%d", c); else sprintf(d, "\"#%06X\"", (unsigned)COULEURS_LIBRES[(c - LIBRE) % (2 * MAXJ + 2)]); }
static void ecrisAvatar(char *d, int t, const Avatar *a) { char c[12], e[12]; ecrisCouleur(c, a->corps); ecrisCouleur(e, a->accent);
	snprintf(d, t, "{\"body\":%s,\"accent\":%s,\"shape\":\"%s\",\"eyes\":\"%s\",\"mouth\":\"%s\",\"hat\":\"%s\",\"extra\":\"%s\",\"pattern\":\"%s\"}", c, e, FORMES[a->forme], YEUX[a->yeux], BOUCHES[a->bouche], CHAPEAUX[a->chapeau], EXTRAS[a->extra], MOTIFS[a->motif]); }

// ───────────── Réception ─────────────
static int parmi(const Js *n, const char **l, int nb, int defaut) { const char *s = jsTxt(n); for (int i = 0; i < nb; i++) if (!strcmp(s, l[i])) return i; return defaut; }
static int couleur(const Js *n, int libre) { const char *s = jsTxt(n); if (*s == '#') { COULEURS_LIBRES[libre] = strtoul(s + 1, NULL, 16) & 0xFFFFFF; return LIBRE + libre; } int v = jsNum(n, 0); return v >= 0 && v < NB_COULEURS ? v : 0; }
static Avatar avatar(const Js *a, int libre) { return (Avatar){couleur(jsCle(a, "body"), libre), couleur(jsCle(a, "accent"), libre + 1), parmi(jsCle(a, "shape"), FORMES, 4, 0), parmi(jsCle(a, "eyes"), YEUX, 7, 0), parmi(jsCle(a, "mouth"), BOUCHES, 7, 0), parmi(jsCle(a, "hat"), CHAPEAUX, NB_CHAPEAUX, 0), parmi(jsCle(a, "extra"), EXTRAS, NB_EXTRAS, 0), parmi(jsCle(a, "pattern"), MOTIFS, 4, 0)}; }
static int qui(const char *id) { if (id && *id) for (int i = 0; i < P->n; i++) if (!strcmp(ids[i], id)) return i; return -1; }
#define CHAQUE(f, o) for (const Js *f = jsFils(o); f; f = jsSuiv(f))
static uint32_t T(const Js *n) { double v = jsNum(n, 0) - base; return v < 1 ? 1 : (uint32_t)v; }      // heure du serveur vers l'heure de la partie
static void infoDit(const char *s) { snprintf(LG.info, sizeof LG.info, "%s", s); LG.infoA = t0; }
static void heure(const Js *n) { double s = jsNum(n, 0) - t0; if (!cale || s > ecart) ecart = s; if (!cale) { base = jsNum(n, 0) - 5000; cale = true; } P->t = P->m.t = (uint32_t)(t0 + ecart - base); }
static void copie(char *d, int t, const char *s) {                // coupe sans casser un caractère accentué
	int n = strlen(s); if (n >= t) { n = t - 1; while (n > 0 && (s[n] & 0xC0) == 0x80) n--; } memcpy(d, s, n); d[n] = 0;
	{ char *w = d; for (unsigned char *q = (unsigned char *)d; *q; ) { int l = *q >= 0xF0 ? 4 : (*q == 0xE2 && q[1] >= 0x98 && q[1] <= 0x9F) || (*q == 0xE2 && q[1] == 0xAD) || (*q == 0xEF && q[1] == 0xB8) ? 3 : 0; if (l) { while (l-- && *q) q++; if (*q == ' ' && w > d && w[-1] == ' ') q++; } else *w++ = *q++; } *w = 0; }        // la police n'a pas d'émojis
	for (char *p = d; (p = strstr(p, "\xE2\x88\x92")); ) { *p = '-'; memmove(p + 1, p + 3, strlen(p + 3) + 1); }        // signe moins typographique
}
static void eclat(int i, int v) { P->m.flash[i] = v; P->m.flashA[i] = P->m.t ? P->m.t : 1; }

static bool nul(const Js *n) { return !n || n->type == JS_NUL; }
static void qui2(const Js *l, int8_t *d, int v) { CHAQUE(f, l) { int i = qui(jsTxt(f)); if (i >= 0) d[i] = v; } }
#include "ligne3.h"
#include "ligne4.h"
static void salon(const Js *s) {
	heure(jsCle(s, "serverNow")); copie(LG.code, sizeof LG.code, jsTxt(jsCle(s, "code")));
	const Js *r = jsCle(s, "settings"), *sv = jsCle(r, "survival"), *g = jsCle(s, "game"); int n = 0; if (g && g->type != JS_OBJET) g = NULL;
	P->regle = !strcmp(jsTxt(jsCle(sv, "rule")), "score") ? REGLE_SCORE : REGLE_VIES; P->viesDepart = jsNum(jsCle(sv, "lives"), 3); P->cible = jsNum(jsCle(sv, "targetScore"), 10); P->diff = parmi(jsCle(r, "botDifficulty"), DIFFS, 3, 1);
	copie(LG.mode, sizeof LG.mode, jsTxt(jsCle(r, "mode"))); modeLit(r); soireeLit(jsCle(s, "soiree")); LG.connu = LG.compatible;
	{ int c = 0; for (int i = 0; i < NB_MG; i++) P->choisis[i] = false; CHAQUE(f, jsCle(r, "miniGames")) { int k = parmi(f, IDS, NB_MG, -1); c++; if (k < 0) LG.compatible = false; else P->choisis[k] = true; } if (!c) LG.compatible = false; }
	char av[MAXJ][24]; int nAv = P->n; memcpy(av, ids, sizeof av); Joueur vieux[MAXJ]; memcpy(vieux, P->j, sizeof vieux);
	P->moi = -1; LG.chef = false; LG.nomChef[0] = 0;
	CHAQUE(p, jsCle(s, "players")) { if (n >= MAXJ) break; const char *id = jsTxt(jsCle(p, "id")); Joueur *j = &P->j[n]; int a = -1; for (int k = 0; k < nAv; k++) if (!strcmp(av[k], id)) a = k;
		memset(j, 0, sizeof *j); if (a >= 0) *j = vieux[a];
		copie(ids[n], 24, id); copie(j->nom, sizeof j->nom, jsTxt(jsCle(p, "name"))); j->av = avatar(jsCle(p, "avatar"), n * 2); j->bot = jsVrai(jsCle(p, "isBot")); j->perso = parmi(jsCle(p, "botPersonality"), PERSOS, NB_PERSOS, 0); j->profil = -1;
		LG.absent[n] = !jsVrai(jsCle(p, "connected")) && !j->bot; if (!strcmp(ids[n], moiId)) P->moi = n;
		if (jsVrai(jsCle(p, "isChef"))) { LG.chef = P->moi == n; copie(LG.nomChef, sizeof LG.nomChef, j->nom); } n++; }
	if (n != nAv || memcmp(av, ids, sizeof av)) if (g && manche == P->manche && n == nAv - 1) {          // quelqu'un est parti en pleine manche : on garde les états alignés sur les places
		int part = 0; while (part < n && !strcmp(av[part], ids[part])) part++; Mini *m = &P->m;
#define DEC(t) memmove(&m->t[part], &m->t[part + 1], (MAXJ - 1 - part) * sizeof m->t[0])
		DEC(joue); DEC(score); DEC(flashA); DEC(flash); DEC(dGenre); DEC(dMs); DEC(index); DEC(bloque); DEC(tapee); DEC(appui); DEC(total); DEC(essai); DEC(hauteur); DEC(choix); DEC(coince); DEC(px); DEC(py); DEC(arrive); DEC(pas); DEC(tours); DEC(mien); DEC(nMien); DEC(verdict); DEC(rec); DEC(tms); DEC(cou); DEC(essais); DEC(gardien); }
	P->n = n;
	if (!g) { if (LG.etat != LG_SALON) LG.etat = LG_SALON; memset(&P->x, 0, sizeof P->x); memset(&P->tb, 0, sizeof P->tb); P->perdu = false; nTraits = 0; manche = -1; P->manche = 0; LG.autre = false; return; }
	if (!LG.connu) P->mode = MO_LIBRE;        // un mode absent de la 3DS : on compte juste des points
	LG.etat = LG_PARTIE; const char *st = jsTxt(jsCle(g, "stage")); const Js *mg = jsCle(g, "miniGame"); int id = parmi(jsCle(mg, "id"), IDS, NB_MG, -1), rd = jsNum(jsCle(g, "round"), 0);
	copie(LG.nomMini, sizeof LG.nomMini, jsTxt(jsCle(mg, "name"))); copie(LG.regles, sizeof LG.regles, jsTxt(jsCle(mg, "rules")));
	for (int i = 0; i < MAXJ; i++) { P->participe[i] = LG.pretA[i] = false; P->gain[i] = 0; P->sorti[i] = false; P->place[i] = -1; P->gagnant[i] = false; }
	CHAQUE(f, jsCle(g, "participants")) { int i = qui(jsTxt(f)); if (i >= 0) P->participe[i] = true; }
	CHAQUE(f, jsCle(g, "ready")) { int i = qui(jsTxt(f)); if (i >= 0) LG.pretA[i] = true; }
	CHAQUE(f, jsCle(g, "standings")) { int i = qui(jsTxt(jsCle(f, "playerId"))); if (i < 0) continue; P->j[i].vies = jsNum(jsCle(f, "lives"), 0); P->j[i].score = jsNum(jsCle(f, "score"), 0); P->j[i].elimine = jsVrai(jsCle(f, "eliminated")); }
	if (rd != manche) { manche = P->manche = rd; uint32_t t = P->m.t; memset(&P->m, 0, sizeof P->m); Mini *m = &P->m; m->t = t; m->id = id < 0 ? 0 : id; m->tour = 1; m->gobelets = 3; m->msEch = 500; m->cible = 3000; m->aQui = m->porteur = m->versQui = m->victime = m->mouv = -1; enAttente = 0; signal = 0; m->phase = 0; m->finPhase = t + 3000; m->fin = t + 35000;
		for (int i = 0; i < MAXJ; i++) { m->joue[i] = P->participe[i]; m->appui[i] = m->choix[i] = -1; } if (m->id == MG_ESCALIER) for (int i = 0; i < MAXJ; i++) m->choix[i] = 0; }
	bool podium = !strcmp(st, "podium"), phase = true; const Js *fin = jsCle(g, "stageEndsAt"); P->finEtape = fin && fin->type == JS_NOMBRE ? T(fin) : 0; P->nHum = P->moi >= 0 && P->participe[P->moi]; P->humains[0] = P->moi; P->passe = 0;
	if (!strcmp(st, "intro")) P->etape = ET_REGLES; else if (!strcmp(st, "countdown")) P->etape = ET_DECOMPTE; else if (!strcmp(st, "play")) P->etape = ET_JEU; else if (!strcmp(st, "results")) P->etape = ET_RESULTATS; else if (podium) P->etape = ET_PODIUM; else if (LG.connu && !strcmp(st, MODE_CLE[P->mode])) { tableLit(jsCle(g, MODE_CLE[P->mode]), P->finEtape); if (P->etape == ET_TABLE) LG.autre = false; return; } else phase = false;
	LG.autre = !podium && (!phase || (id < 0 && strcmp(st, "results")));
	if (LG.autre && phase && P->etape == ET_REGLES && P->moi >= 0 && P->participe[P->moi] && !LG.pretA[P->moi]) envoie("game:ready", NULL, K_SILENCE);   // un jeu absent de la 3DS ne doit pas faire attendre les autres
	const Js *lr = jsCle(g, "lastResult"); int pl = 0;
	CHAQUE(gr, jsCle(lr, "ranking")) { CHAQUE(f, gr) { int i = qui(jsTxt(f)); if (i >= 0) P->place[i] = pl; } pl++; }
	CHAQUE(c, jsCle(lr, "changes")) { int i = qui(jsTxt(jsCle(c, "playerId"))); if (i < 0) continue; P->gain[i] = jsNum(jsCle(c, "lives"), 0) + jsNum(jsCle(c, "points"), 0); P->sorti[i] = jsVrai(jsCle(c, "eliminated")); }
	if (P->etape == ET_RESULTATS) for (int i = 0; i < P->n; i++) if (P->participe[i] && P->place[i] < 0) P->participe[i] = false;
	if (podium) { CHAQUE(f, jsCle(g, "winners")) { int i = qui(jsTxt(f)); if (i >= 0) P->gagnant[i] = true; } partieRangs(P); }
}
static void scores(const Js *o, int *d) { CHAQUE(f, o) { int i = qui(f->cle); if (i >= 0) d[i] = jsNum(f, 0); } }
static void lisActes(const Js *o) { int i = qui(o->cle), n = 0; uint16_t a[MAXACT]; if (i < 0 || i == P->moi) return; CHAQUE(f, o) if (n < MAXACT) a[n++] = jsNum(f, 0); courseRecoit(&P->m, i, a, n); }
static void prises(const Js *o) { int i = qui(o->cle); if (i >= 0) CHAQUE(f, o) { int id = jsNum(f, -1); if (id >= 0 && id < TAUPES_ID) P->m.tapee[i][id] = 1; } }
#include "ligne2.h"
static void mini(const Js *s) {
	Mini *m = &P->m; const char *ph = jsTxt(jsCle(s, "phase")); bool fini = !strcmp(ph, "done"); uint32_t fp = T(jsCle(s, "phaseEndsAt"));
	switch (m->id) {
		case MG_DEGAINE: { m->tour = fmin(3, fmax(1, jsNum(jsCle(s, "turn"), 1))); int sg = jsNum(jsCle(s, "signal"), 0), np = !strcmp(ph, "go") ? DEG_GO : !strcmp(ph, "wait") ? DEG_ATTENTE : DEG_FIN;
			if (np == DEG_GO && (m->phase != DEG_GO || sg != signal)) { goLocal = t0; m->goA = m->t; } signal = sg; m->phase = np;
			CHAQUE(o, jsCle(s, "outcomes")) { int i = qui(o->cle), k = 0; if (i < 0) continue; CHAQUE(r, o) { if (k >= 3) break; const char *g = jsTxt(jsCle(r, "kind")); int v = !strcmp(g, "time") ? DEG_TEMPS : !strcmp(g, "false-start") ? DEG_FAUX : !strcmp(g, "miss") ? DEG_RATE : DEG_RIEN; if (v && !m->dGenre[i][k]) { eclat(i, v == DEG_TEMPS ? 1 : -1); } if (v) { m->dGenre[i][k] = v; m->dMs[i][k] = v == DEG_TEMPS ? (int)jsNum(jsCle(r, "ms"), 0) : v == DEG_FAUX ? 2000 : 1500; } k++; } }
			scores(jsCle(s, "totals"), m->score); break; }
		case MG_CALCUL: case MG_COULEURS: m->fin = T(jsCle(s, "endsAt")); CHAQUE(o, jsCle(s, "progress")) { int i = qui(o->cle); if (i < 0) continue; int v = jsNum(jsCle(o, "score"), 0); if (v > m->score[i] && i != P->moi) eclat(i, 1); m->score[i] = v; } break;
		case MG_TAUPES: { m->fin = T(jsCle(s, "endsAt")); bool vu[MAXTAUPES] = {0};
			CHAQUE(o, jsCle(s, "moles")) { int id = jsNum(jsCle(o, "id"), 0), k = -1; for (int i = 0; i < MAXTAUPES; i++) if (m->taupes[i].on && m->taupes[i].id == id) k = i;
				if (k < 0) { for (int i = 0; i < MAXTAUPES && k < 0; i++) if (!m->taupes[i].on) k = i; if (k < 0) continue; Taupe *t = &m->taupes[k]; memset(t, 0, sizeof *t); t->on = true; t->id = id; t->trou = (int)jsNum(jsCle(o, "hole"), 0) % TROUS; t->doree = jsVrai(jsCle(o, "golden")); t->de = m->t; m->taupeId++; }
				m->taupes[k].a = T(jsCle(o, "until")); vu[k] = true; }
			for (int i = 0; i < MAXTAUPES; i++) if (m->taupes[i].on && !vu[i] && m->taupes[i].a > m->t) m->taupes[i].a = m->t;
			CHAQUE(o, jsCle(s, "hits")) { int i = qui(o->cle); if (i >= 0) CHAQUE(f, o) { int id = jsNum(f, -1); if (id >= 0 && id < TAUPES_ID) m->tapee[i][id] = 1; } }
			CHAQUE(o, jsCle(s, "scores")) { int i = qui(o->cle); if (i < 0) continue; int v = jsNum(o, 0), d = v - m->score[i]; if (d) eclat(i, d >= 2 ? 2 : d > 0 ? 1 : -1); m->score[i] = v; } break; }
		case MG_CHRONO: case MG_TREMPLIN: case MG_LIANE: case MG_PHOTO: case MG_RESSORT: case MG_ARTIFICE: case MG_CHAMBOULE: case MG_PAS: { bool ch = m->id == MG_CHRONO; int r = jsNum(jsCle(s, "round"), 1), np = !strcmp(ph, "ready") ? CH_PRET : !strcmp(ph, "run") ? CH_COURSE : CH_RESULTAT; if (fini) { scores(jsCle(s, "totals"), m->score); break; }
			if (r != m->tour || (np == CH_PRET && m->phase != CH_PRET)) for (int i = 0; i < MAXJ; i++) m->appui[i] = -1;
			m->tour = r; const Js *pa = jsCle(s, "params"); m->cible = fmax(500, ch ? jsNum(jsCle(s, "target"), 3000) : m->id == MG_LIANE ? jsNum(jsCle(pa, "period"), 2000) : m->id == MG_PHOTO ? jsNum(jsCle(pa, "length"), 8000) : jsNum(jsCle(pa, "ramp"), 3000));
			if (m->id == MG_ARTIFICE) { m->cible = fmax(500, jsNum(jsCle(pa, "peak"), 1800)); m->f0 = jsNum(jsCle(pa, "height"), .8); m->demande = (int)jsNum(jsCle(pa, "color"), 0) % 6; }
			if (m->id == MG_CHAMBOULE) { m->cible = fmax(300, jsNum(jsCle(pa, "period"), 2000)); m->f0 = jsNum(jsCle(pa, "center"), 0); }
			if (m->id == MG_PAS) { m->cible = fmax(100, jsNum(jsCle(pa, "pace"), 500)); m->demande = jsNum(jsCle(pa, "target"), 15); }
			if (m->id == MG_RESSORT) { m->f0 = fmax(1e-5, jsNum(jsCle(pa, "f0"), .0006)); m->accel = fmax(1e-9, jsNum(jsCle(pa, "accel"), 1.3e-7)); }
			if (m->id == MG_PHOTO) { m->pic = jsNum(jsCle(pa, "peakAt"), 4000); m->large = fmax(50, jsNum(jsCle(pa, "width"), 200)); m->nFaux = 0; CHAQUE(f, jsCle(pa, "fakes")) if (m->nFaux < 6) { m->faux[m->nFaux][0] = jsNum(jsCle(f, "at"), 0); m->faux[m->nFaux++][1] = jsNum(jsCle(f, "height"), 0); } }
			 m->finPhase = fp; if (np >= CH_COURSE) m->depart = T(jsCle(s, "startedAt")); if (m->depart > m->t) m->depart = m->t; m->phase = np;
			CHAQUE(f, jsCle(s, ch ? "stopped" : "pressed")) { int i = qui(jsTxt(f)); if (i >= 0 && m->appui[i] < 0) m->appui[i] = m->t - m->depart; }
			bool neuf = np != m->phase0; m->phase0 = np;
			if (np == CH_RESULTAT) for (int i = 0; i < P->n; i++) if (m->joue[i]) {
				if (ch) { const Js *f = jsCle(jsCle(s, "stops"), ids[i]); m->appui[i] = f && f->type == JS_NOMBRE ? f->num : -1; m->essai[i] = m->appui[i] < 0 ? 5000 : m->appui[i] - m->cible; }
				else { const Js *f = jsCle(jsCle(s, "results"), ids[i]); m->appui[i] = jsNum(jsCle(f, "t"), -1); m->essai[i] = jsNum(jsCle(f, "score"), 0); if (neuf) eclat(i, m->essai[i] ? 1 : -1); } }
			scores(jsCle(s, "totals"), m->score); memcpy(m->total, m->score, sizeof m->total); break; }
		case MG_LABYRINTHE: { int k = 0; m->fin = T(jsCle(s, "endsAt")); if (!m->tapee[0][0]) { m->tapee[0][0] = 1; CHAQUE(f, jsCle(s, "cells")) if (k < LAB * LAB) m->cases[k++] = (int)jsNum(f, 0) & 15; labDistances(m); }
			CHAQUE(o, jsCle(s, "positions")) { int i = qui(o->cle); if (i < 0 || (i == P->moi && m->pas[i] && m->t - m->pas[i] < 600)) continue; m->px[i] = (int)jsNum(jsCle(o, "x"), 0) % LAB; m->py[i] = (int)jsNum(jsCle(o, "y"), 0) % LAB; m->score[i] = m->dist[m->py[i] * LAB + m->px[i]]; }        // mon pion avance sans attendre le serveur
			CHAQUE(f, jsCle(s, "arrived")) { int i = qui(jsTxt(f)); if (i >= 0 && !m->arrive[i]) { m->arrive[i] = m->t; m->px[i] = m->py[i] = LAB - 1; m->score[i] = 0; eclat(i, 1); } } break; }
		case MG_COUPDOEIL: case MG_VAETVIENT: { if (fini) break; bool oe = m->id == MG_COUPDOEIL; int r = jsNum(jsCle(s, "round"), 1), np = !strcmp(ph, "answer") ? CO_REPOND : !strcmp(ph, "reveal") ? CO_REVELE : CO_MONTRE; bool neuf = np != m->phase || r != m->tour;
			if (r != m->tour || (neuf && np == CO_MONTRE)) { for (int i = 0; i < MAXJ; i++) m->choix[i] = -1; m->mouv = 0; m->mouvA = 0; } m->tour = r; m->phase = np; m->finPhase = fp;
			if (oe) { const Js *l = jsCle(s, "shapes"); m->demande = parmi(jsCle(s, "ask"), GENRES, 4, 0); if (l && l->type == JS_LISTE) { m->nFormes = 0; CHAQUE(f, l) if (m->nFormes < 32) m->formes[m->nFormes++] = (Forme){parmi(jsCle(f, "kind"), GENRES, 4, 0), jsNum(jsCle(f, "x"), 50), jsNum(jsCle(f, "y"), 50), (int)jsNum(jsCle(f, "color"), 0) % 6, jsNum(jsCle(f, "size"), 1) * 100}; } }
			else { if (!m->mouv) m->dedans = m->depart0 = jsNum(jsCle(s, "start"), 0); const Js *mv = jsCle(s, "move"); if (mv && mv->type == JS_OBJET) { int id = jsNum(jsCle(mv, "id"), 0) + 1; if (id != m->taupeId) { m->taupeId = id; m->mouv++; m->mouvA = m->t; m->sort = !strcmp(jsTxt(jsCle(mv, "dir")), "out"); m->demande = jsNum(jsCle(mv, "count"), 1); m->dedans += m->sort ? -m->demande : m->demande; } } }
			CHAQUE(f, jsCle(s, "answered")) { int i = qui(jsTxt(f)); if (i >= 0 && m->choix[i] < 0) m->choix[i] = 100; }      // 100 : a répondu, on ne sait pas encore quoi
			if (np == CO_REVELE) { m->reponse = jsNum(jsCle(s, oe ? "count" : "inside"), 0); scores(jsCle(s, "answers"), m->choix); if (neuf) for (int i = 0; i < P->n; i++) if (m->joue[i]) eclat(i, abs(m->choix[i] - m->reponse) <= 1 ? 1 : -1); }
			scores(jsCle(s, "scores"), m->score); break; }
		case MG_BANDITS: { m->fin = T(jsCle(s, "endsAt")); bool vu[MAXTAUPES] = {0};
			CHAQUE(o, jsCle(s, "popups")) { int id = jsNum(jsCle(o, "id"), 0), k = -1; for (int i = 0; i < MAXTAUPES; i++) if (m->taupes[i].on && m->taupes[i].id == id) k = i;
				if (k < 0) { for (int i = 0; i < MAXTAUPES && k < 0; i++) if (!m->taupes[i].on) k = i; if (k < 0) continue; Taupe *t = &m->taupes[k]; memset(t, 0, sizeof *t); t->on = true; t->id = id; t->trou = (int)jsNum(jsCle(o, "window"), 0) % FENETRES; t->doree = strcmp(jsTxt(jsCle(o, "kind")), "bandit") != 0; t->de = m->t; m->taupeId++; }
				m->taupes[k].a = T(jsCle(o, "until")); vu[k] = true; }
			for (int i = 0; i < MAXTAUPES; i++) if (m->taupes[i].on && !vu[i] && m->taupes[i].a > m->t) m->taupes[i].a = m->t;
			CHAQUE(o, jsCle(s, "hits")) { int i = qui(o->cle); if (i >= 0) CHAQUE(f, o) { int id = jsNum(f, -1); if (id >= 0 && id < TAUPES_ID) m->tapee[i][id] = 1; } }
			CHAQUE(o, jsCle(s, "scores")) { int i = qui(o->cle); if (i < 0) continue; int v = jsNum(o, 0); if (v != m->score[i]) eclat(i, v > m->score[i] ? 1 : -1); m->score[i] = v; } break; }
		case MG_CADEAUX: m->fin = T(jsCle(s, "endsAt")); CHAQUE(o, jsCle(s, "towers")) { int i = qui(o->cle), k = 0; if (i < 0) continue; Tour *u = &m->tours[i]; int av = u->nb; bool tombait = u->tombe;
				CHAQUE(q, jsCle(o, "blocks")) if (k <= CADEAUX) { const Js *g = jsFils(q); u->b[k][0] = jsNum(g, 0) * 10; u->b[k++][1] = jsNum(jsSuiv(g), 0) * 10; } u->nb = k ? k - 1 : 0; u->fini = jsVrai(jsCle(o, "done")); u->tombe = jsVrai(jsCle(o, "fell")); u->nait = T(jsCle(o, "spawnAt")); m->score[i] = u->nb;
				if (u->nb != av) { eclat(i, u->nb && u->b[u->nb][0] == u->b[u->nb - 1][0] && u->b[u->nb][1] == u->b[u->nb - 1][1] ? 2 : 1); m->botPret[i] = false; } else if (u->tombe && !tombait) eclat(i, -1); } break;
		case MG_ESCALIER: { int r = jsNum(jsCle(s, "round"), 1); bool rev = strcmp(ph, "choose"); if (fini) break; if (r != m->tour || (!rev && m->phase == ESC_REVELE)) for (int i = 0; i < MAXJ; i++) { m->choix[i] = 0; m->coince[i] = false; } m->tour = r; m->finPhase = fp; m->phase = rev ? ESC_REVELE : ESC_CHOIX;
			CHAQUE(f, jsCle(s, "chosen")) { int i = qui(jsTxt(f)); if (i >= 0 && !m->choix[i]) m->choix[i] = 1; } if (rev) scores(jsCle(s, "picks"), m->choix); CHAQUE(f, jsCle(s, "blocked")) { int i = qui(jsTxt(f)); if (i >= 0) m->coince[i] = true; }
			scores(jsCle(s, "heights"), m->hauteur); memcpy(m->score, m->hauteur, sizeof m->score); m->aQui = P->moi >= 0 && m->joue[P->moi] && !m->choix[P->moi] ? P->moi : -1; break; }
		case MG_GOBELETS: { if (fini) break; int r = jsNum(jsCle(s, "round"), 1), np = !strcmp(ph, "show") ? GOB_MONTRE : !strcmp(ph, "shuffle") ? GOB_MELANGE : !strcmp(ph, "ask") ? GOB_CHOIX : GOB_REVELE, k = 0; bool neuf = np != m->phase; if (r != m->tour || np == GOB_MONTRE) for (int i = 0; i < MAXJ; i++) m->choix[i] = -1;
			m->tour = r; m->gobelets = fmin(5, fmax(2, jsNum(jsCle(s, "cups"), 3))); m->msEch = fmax(100, jsNum(jsCle(s, "swapMs"), 500)); m->balle = jsNum(jsCle(s, "start"), 0); m->finPhase = fp;
			CHAQUE(e, jsCle(s, "swaps")) { if (k >= 12) break; const Js *a = jsFils(e); m->ech[k][0] = jsNum(a, 0); m->ech[k++][1] = jsNum(jsSuiv(a), 0); } m->nEch = k; if (np == GOB_MELANGE) m->depart = T(jsCle(s, "shuffleAt")); m->phase = np;
			if (m->depart > m->t) m->depart = m->t;
			if (np == GOB_REVELE) { m->reponse = jsNum(jsCle(s, "answer"), 0); bool ok[MAXJ] = {0}; CHAQUE(f, jsCle(s, "correct")) { int i = qui(jsTxt(f)); if (i >= 0) ok[i] = true; } for (int i = 0; i < P->n; i++) if (m->joue[i]) { if (ok[i]) m->choix[i] = m->reponse; if (neuf) eclat(i, ok[i] ? 1 : -1); } }
			scores(jsCle(s, "scores"), m->score); break; }
		default: mini2(s); break;
	}
}
static void prive(const Js *d) {
	Mini *m = &P->m; int h = P->moi; if (h < 0) return; const char *w = jsTxt(jsCle(d, "__whisper")); if (*w) { infoDit(w); return; } if (m->id > MG_CADEAUX) { prive2(d); return; }
	const Js *q = jsCle(d, "question"), *l = jsCle(d, "last"); if (!q) return;
	m->index[h] = jsNum(jsCle(d, "index"), 0); m->botPret[h] = false; if (*jsTxt(l)) eclat(h, !strcmp(jsTxt(l), "juste") ? 1 : -1);
	if (m->id == MG_CALCUL) { copie(m->q.texte, sizeof m->q.texte, jsTxt(q)); if (!m->q.texte[0]) copie(m->q.texte, sizeof m->q.texte, "?"); }
	if (m->id == MG_COULEURS) { m->c.mot = parmi(jsCle(q, "word"), COUL, 5, 0); m->c.encre = parmi(jsCle(q, "ink"), COUL, 5, 1); int k = 0; CHAQUE(f, jsCle(q, "choices")) if (k < 4) m->c.choix[k++] = parmi(f, COUL, 5, 0); const Js *b = jsCle(d, "lockedUntil"); m->bloque[h] = jsNum(b, 0) > 0 ? T(b) : 0; }
}
static void finLigne(const char *s) { lieFerme(); snprintf(LG.erreur, sizeof LG.erreur, "%s", s); LG.etat = LG_RIEN; placeOk = false; moiId[0] = 0; P->enLigne = false; P->n = 0; P->moi = -1; LG.autre = false; }
static void reponse(int n, const Js *r) {
	int g = attente[n % 64]; attente[n % 64] = K_RIEN; bool ok = jsVrai(jsCle(r, "ok")); const Js *d = jsCle(r, "data"); const char *e = jsTxt(jsCle(r, "error"));
	switch (g) {
		case K_PLACE: case K_REPRISE: if (!ok) { char b[140]; copie(b, sizeof b, e); finLigne(b); return; }
			{ char c[24], t[160]; jsEchappe(c, sizeof c, jsTxt(jsCle(d, "code"))); jsEchappe(t, sizeof t, jsTxt(jsCle(d, "token"))); snprintf(place, sizeof place, "{\"code\":%s,\"token\":%s}", c, t); copie(moiId, sizeof moiId, jsTxt(jsCle(d, "playerId"))); placeOk = true; essais = 0; P->enLigne = true; P->moi = qui(moiId); if (LG.etat != LG_PARTIE) LG.etat = LG_SALON; if (but) { but = false; envoie("chef:updateSettings", voulus, K_RIEN); } } break;
		case K_TROUVE: if (ok) { copie(profilId, sizeof profilId, jsTxt(jsCle(d, "id"))); LG.relie = jsVrai(jsCle(d, "hasPin")) ? RL_PIN : RL_CONFIRME; }
			else { char a[400], q[100], c[560]; ecrisAvatar(a, sizeof a, &avRelie); jsEchappe(q, sizeof q, nomRelie); snprintf(c, sizeof c, "{\"name\":%s,\"avatar\":%s}", q, a); envoie("profile:create", c, K_PROFIL); } break;
		case K_PROFIL: if (ok) { copie(LG.jeton, sizeof LG.jeton, jsTxt(jsCle(d, "token"))); LG.relie = RL_FAIT; } else { copie(LG.erreur, sizeof LG.erreur, e); LG.relie = RL_ERREUR; } break;
		case K_MAJ: if (ok) LG.relie = RL_FAIT; else { copie(LG.erreur, sizeof LG.erreur, e); LG.relie = RL_ERREUR; } break;
		case K_RIEN: if (!ok) { char b[140]; copie(b, sizeof b, e); infoDit(b); } break;
	}
}
static void recu(char *s) {
	char genre = *s++; int n = 0; bool id = false; while (*s >= '0' && *s <= '9') { n = n * 10 + *s++ - '0'; id = true; }
	const Js *l = jsLis(s), *a = jsFils(l), *b = jsSuiv(a); if (!l || l->type != JS_LISTE) return;
	if (genre == '3') { if (id) reponse(n, a); return; }
	const char *ev = jsTxt(a);
	if (!strcmp(ev, "room:state")) { if (placeOk || LG.etat == LG_CONNEXION || LG.etat == LG_REPRISE) salon(b); }
	else if (!strcmp(ev, "mg:state") && jsVrai(jsCle(jsCle(b, "state"), "ink"))) lisEncre(jsCle(b, "state"));
	else if (!strcmp(ev, "mg:state")) { if (jsNum(jsCle(b, "round"), -1) == P->manche && !LG.autre) mini(jsCle(b, "state")); }
	else if (!strcmp(ev, "mg:private")) { if (jsNum(jsCle(b, "round"), -1) == P->manche && !LG.autre) prive(jsCle(b, "data")); }
	else if (!strcmp(ev, "board:private")) { int k = 0; prives(b); memset(mesObjets, 0, sizeof mesObjets); CHAQUE(f, jsCle(b, "items")) if (k < 4) { int o = parmi(f, OBJET_ID, 5, 0); if (o) mesObjets[k++] = o; } if (P->moi >= 0) memcpy(P->pl.obj[P->moi], mesObjets, 4); }
	else if (!strcmp(ev, "room:notice")) { char t[140]; copie(t, sizeof t, jsTxt(jsCle(b, "message"))); infoDit(t); }
	else if (!strcmp(ev, "room:closed")) { char t[140]; copie(t, sizeof t, jsTxt(jsCle(b, "reason"))); finLigne(*t ? t : "Le salon est fermé."); }
	else if (!strcmp(ev, "room:kicked")) finLigne("Le chef t'a retiré du salon.");
	else if (!strcmp(ev, "server:stopping")) infoDit("Le serveur redémarre...");
}

// ───────────── Vie de la liaison ─────────────
static void ouvre(const char *s, const char *ev, const char *corps, int genre) { if (s != serveur) snprintf(serveur, sizeof serveur, "%s", s); LG.erreur[0] = LG.info[0] = 0; genreSuite = genre; snprintf(suite, sizeof suite, "%s\n%s", ev, corps); cale = false; lieOuvre(serveur); }
void ligneDebut(Partie *p) { P = p; lieInit(); }
static void entre(void) { LG.etat = LG_CONNEXION; LG.autre = false; placeOk = false; essais = 0; moiId[0] = 0; P->n = 0; P->moi = -1; manche = -1; P->manche = 0; memset(ids, 0, sizeof ids); }
void ligneCree(const char *s, const char *nom, const char *jeton) { char i[200], c[220]; identite(i, sizeof i, nom, jeton); snprintf(c, sizeof c, "{%s}", i); composeReglages(voulus, sizeof voulus); entre(); but = true; ouvre(s, "player:create", c, K_PLACE); }
void ligneRejoint(const char *s, const char *nom, const char *jeton, const char *code) { char i[200], c[260]; identite(i, sizeof i, nom, jeton); snprintf(c, sizeof c, "{%s,\"code\":\"%.4s\"}", i, code); entre(); but = false; ouvre(s, "player:join", c, K_PLACE); }
void ligneQuitte(void) { if (placeOk && lieEtat() == L_PRET) { envoie("player:leave", NULL, K_SILENCE); lieTermine(); } finLigne(""); }
void ligneMaj(uint32_t ms) {
	t0 = ms; EtatLien e = lieEtat();
	if (e == L_PRET && suite[0]) { char *c = strchr(suite, '\n'); *c++ = 0; envoie(suite, c, genreSuite); suite[0] = 0; }
	char *m; int n = 0; while (n++ < 24 && (m = lieRecoit())) { recu(m); free(m); }
	if (cale && (LG.etat == LG_PARTIE || LG.etat == LG_SALON)) { P->t = P->m.t = (uint32_t)(t0 + ecart - base); Mini *k = &P->m; if (k->id == MG_TAUPES || k->id == MG_BANDITS) for (int i = 0; i < MAXTAUPES; i++) if (k->taupes[i].on && k->t > k->taupes[i].a + 250) k->taupes[i].on = false; if (k->id > MG_CADEAUX && LG.etat == LG_PARTIE && P->etape == ET_JEU && !LG.autre) ligneMaj2(); if (LG.etat == LG_PARTIE) encreMaj(); }
	e = lieEtat();
	if (e == L_ERREUR || (e == L_FERME && (LG.etat != LG_RIEN && LG.etat != LG_REPRISE))) {
		char b[140]; snprintf(b, sizeof b, "%s", *lieErreur() ? lieErreur() : "Liaison perdue.");
		if (placeOk && essais < 8) { lieFerme(); LG.etat = LG_REPRISE; reprise = t0 + 800 + essais * 700; essais++; }      // on garde sa place : le serveur nous attend
		else if (LG.relie == RL_CHERCHE) { lieFerme(); snprintf(LG.erreur, sizeof LG.erreur, "%s", b); LG.relie = RL_ERREUR; }
		else if (LG.etat != LG_RIEN) finLigne(b);
		else lieFerme();
	}
	if (LG.etat == LG_REPRISE && lieEtat() == L_FERME && (int32_t)(t0 - reprise) >= 0) { char c[260]; snprintf(c, sizeof c, "%s", place); ouvre(serveur, "player:resume", c, K_REPRISE); }
	if ((LG.relie == RL_FAIT || LG.relie == RL_ERREUR) && LG.etat == LG_RIEN && lieEtat() == L_PRET) lieFerme();
}

// ───────────── Actions ─────────────
void lignePret(void) { envoie("game:ready", NULL, K_SILENCE); if (P->moi >= 0) LG.pretA[P->moi] = true; }
void ligneBot(int p) { char b[60]; snprintf(b, sizeof b, "{\"personality\":\"%s\"}", PERSOS[p % NB_PERSOS]); envoie("chef:addBot", b, K_RIEN); }
void ligneRetire(int i) { if (i < 0 || i >= P->n) return; char b[60]; snprintf(b, sizeof b, "{\"playerId\":\"%s\"}", ids[i]); envoie(P->j[i].bot ? "chef:removeBot" : "chef:kick", b, K_RIEN); }
static void composeReglages(char *b, int t) {
	char l[700] = "", md[700]; int c = 0; modeEcrit(md, sizeof md); for (int i = 0; i < NB_MG; i++) c += P->choisis[i];
	for (int i = 0; i < NB_MG; i++) if (!c || P->choisis[i]) { if (*l) strcat(l, ","); strcat(l, "\""); strcat(l, IDS[i]); strcat(l, "\""); }
	snprintf(b, t, "{\"mode\":\"%s\",%s\"botDifficulty\":\"%s\",\"survival\":{\"rule\":\"%s\",\"lives\":%d,\"targetScore\":%d},\"miniGames\":[%s]}", MODE_ID[P->mode], md, DIFFS[P->diff], P->regle == REGLE_VIES ? "vies" : "score", P->viesDepart, P->cible, l);
}
void ligneReglages(void) { char b[1900]; composeReglages(b, sizeof b); envoie("chef:updateSettings", b, K_RIEN); }
void ligneLance(void) { envoie("chef:start", NULL, K_RIEN); }
void ligneRejoue(void) { envoie("chef:replay", NULL, K_RIEN); }
void ligneSalon(void) { envoie("chef:backToLobby", NULL, K_RIEN); }
void ligneJoue(int v) {
	if (LG.etat == LG_PARTIE && P->etape == ET_TABLE && !LG.autre) { ligneTable(v); return; }
	Mini *m = &P->m; int h = P->moi; char b[160]; if (LG.etat != LG_PARTIE || P->etape != ET_JEU || LG.autre || h < 0 || !m->joue[h]) return; int t = m->t - m->depart;
	switch (m->id) {
		case MG_DEGAINE: if (m->phase == DEG_FIN || m->dGenre[h][m->tour - 1] || m->botPret[h]) return; if (m->phase == DEG_GO) snprintf(b, sizeof b, "{\"kind\":\"tap\",\"signal\":%d,\"reactionMs\":%u}", signal, (unsigned)(t0 - goLocal)); else snprintf(b, sizeof b, "{\"kind\":\"tap\",\"signal\":%d}", signal); entree(b); break;
		case MG_CALCUL: if (m->botPret[h]) return; m->botPret[h] = true; snprintf(b, sizeof b, "{\"index\":%d,\"answer\":%d}", m->index[h], v); entree(b); break;       // botPret : réponse en route
		case MG_COULEURS: if (m->botPret[h] || m->t < m->bloque[h] || v < 0 || v > 4) return; m->botPret[h] = true; snprintf(b, sizeof b, "{\"index\":%d,\"answer\":\"%s\"}", m->index[h], COUL[v]); entree(b); break;
		case MG_TAUPES: { int k = -1; for (int i = 0; i < MAXTAUPES; i++) { Taupe *q = &m->taupes[i]; if (q->on && q->trou == v && q->id < TAUPES_ID && m->t <= q->a + 120) { if (m->tapee[h][q->id]) return; k = i; } } if (k >= 0) { m->tapee[h][m->taupes[k].id] = 1; snprintf(b, sizeof b, "{\"hole\":%d,\"mole\":%d}", v, m->taupes[k].id); } else snprintf(b, sizeof b, "{\"hole\":%d}", v); entree(b); break; }
		case MG_CHRONO: if (m->phase != CH_COURSE || m->appui[h] >= 0) return; m->appui[h] = t; snprintf(b, sizeof b, "{\"round\":%d,\"elapsed\":%d}", m->tour, t); entree(b); break;
		case MG_TREMPLIN: case MG_LIANE: case MG_PHOTO: case MG_RESSORT: case MG_ARTIFICE: case MG_CHAMBOULE: case MG_PAS: if (m->phase != TR_COURSE || m->appui[h] >= 0) return; m->appui[h] = t; snprintf(b, sizeof b, "{\"round\":%d,\"t\":%d}", m->tour, t); entree(b); break;
		case MG_LABYRINTHE: if (!labPasse(m, h, v)) return; snprintf(b, sizeof b, "{\"dir\":\"%s\"}", SENS[v]); entree(b); break;
		case MG_COUPDOEIL: case MG_VAETVIENT: if (m->phase != CO_REPOND || m->choix[h] >= 0 || v < 0 || v > 99) return; m->choix[h] = v; snprintf(b, sizeof b, "{\"round\":%d,\"answer\":%d}", m->tour, v); entree(b); break;
		case MG_BANDITS: for (int i = 0; i < MAXTAUPES; i++) { Taupe *q = &m->taupes[i]; if (q->on && q->trou == v && q->id < TAUPES_ID && m->t <= q->a + 120 && !m->tapee[h][q->id]) { m->tapee[h][q->id] = 1; snprintf(b, sizeof b, "{\"popup\":%d}", q->id); entree(b); return; } } break;
		case MG_CADEAUX: { Tour *u = &m->tours[h]; if (u->fini || m->botPret[h] || m->t < u->nait) return; m->botPret[h] = true; snprintf(b, sizeof b, "{\"gift\":%d,\"t\":%d}", u->nb, (int)(m->t - u->nait)); entree(b); break; }
		case MG_ESCALIER: if (m->phase != ESC_CHOIX || m->aQui != h || v < 1 || v > 3) return; m->choix[h] = v; m->aQui = -1; snprintf(b, sizeof b, "{\"round\":%d,\"steps\":%d}", m->tour, v); entree(b); break;
		case MG_GOBELETS: if (m->phase != GOB_CHOIX || m->choix[h] >= 0 || v < 0 || v >= m->gobelets) return; m->choix[h] = v; snprintf(b, sizeof b, "{\"round\":%d,\"pick\":%d}", m->tour, v); entree(b); break;
		default: ligneJoue2(v); break;
	}
}

// ───────────── Profil du site ─────────────
void ligneRelie(const char *s, const char *nom, const Avatar *a) { char q[100], c[120]; avRelie = *a; snprintf(nomRelie, sizeof nomRelie, "%s", nom); LG.relie = RL_CHERCHE; jsEchappe(q, sizeof q, nom); snprintf(c, sizeof c, "{\"name\":%s}", q); ouvre(s, "profile:find", c, K_TROUVE); }
void ligneConfirme(const char *pin) { char b[120]; if (pin && *pin) snprintf(b, sizeof b, "{\"profileId\":\"%s\",\"pin\":\"%.4s\"}", profilId, pin); else snprintf(b, sizeof b, "{\"profileId\":\"%s\"}", profilId); LG.relie = RL_CHERCHE; if (lieEtat() == L_PRET) envoie("profile:unlock", b, K_PROFIL); else ouvre(serveur, "profile:unlock", b, K_PROFIL); }
void ligneEnvoieAvatar(const char *s, const char *jeton, const Avatar *a) { char v[400], j[160], c[590]; ecrisAvatar(v, sizeof v, a); jsEchappe(j, sizeof j, jeton); snprintf(c, sizeof c, "{\"token\":%s,\"avatar\":%s}", j, v); LG.relie = RL_CHERCHE; LG.jeton[0] = 0; ouvre(s, "profile:update", c, K_MAJ); }
