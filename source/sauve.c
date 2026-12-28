#include "appli.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#define MARQUE 0x315A5231           // enligne.bin, et sauvegarde.bin jusqu'à la 0.2 (8 mini-jeux)
#define MARQUE2 0x325A5231          // 0.3 : 16 mini-jeux
#define MARQUE3 0x335A5231
#define FIC "sdmc:/3ds/RzParty/sauvegarde.bin"
#define FICJ "sdmc:/3ds/RzParty/enligne.bin"
Sauvegarde S; Jetons J;
static void ecris(const char *fic, const void *d, size_t n) {   // écrit à côté puis remplace : une coupure ne perd rien
	char t[64]; snprintf(t, sizeof t, "%s.tmp", fic); mkdir("sdmc:/3ds", 0777); mkdir("sdmc:/3ds/RzParty", 0777); FILE *f = fopen(t, "wb"); if (!f) return;
	bool ok = fwrite(d, n, 1, f) == 1; ok &= fclose(f) == 0; if (ok) { remove(fic); rename(t, fic); }
}
void jetonsEcrit(void) { ecris(FICJ, &J, sizeof J); }
static void jetonsLit(void) {
	FILE *f = fopen(FICJ, "rb"); bool ok = f && fread(&J, sizeof J, 1, f) == 1 && J.marque == MARQUE; if (f) fclose(f);
	if (!ok) { memset(&J, 0, sizeof J); J.marque = MARQUE; snprintf(J.serveur, sizeof J.serveur, SERVEUR); }
	J.serveur[sizeof J.serveur - 1] = 0; for (int i = 0; i < MAXPROFILS; i++) J.jeton[i][JETON - 1] = 0; if (J.moi < 0 || J.moi >= S.nProfils) J.moi = 0;
}
// Les sauvegardes d'avant n'ont pas le même nombre de mini-jeux : même ordre de champs, tailles différentes. On garde tout, les nouveaux jeux sont cochés.
static bool reprend(uint32_t marque, int n) {
	static uint8_t t[sizeof S]; size_t tete_ = 8 + sizeof S.p, taille = tete_ + n * sizeof(Record) + 6 + n; FILE *f = fopen(FIC, "rb"); if (!f) return false;
	size_t lu = fread(t, 1, sizeof t, f); fclose(f); uint32_t mq; memcpy(&mq, t, 4); if (lu < taille || mq != marque) return false;
	memset(&S, 0, sizeof S); memcpy(&S, t, tete_); S.marque = MARQUE3; uint8_t *q = t + tete_; memcpy(S.r, q, n * sizeof(Record)); q += n * sizeof(Record); memcpy(&S.musique, q, 6); memset(S.choisis, 1, sizeof S.choisis); memcpy(S.choisis, q + 6, n);
	return S.nProfils >= 0 && S.nProfils <= MAXPROFILS;
}
void sauveLit(void) {
	FILE *f = fopen(FIC, "rb"); bool ok = f && fread(&S, sizeof S, 1, f) == 1 && S.marque == MARQUE3 && S.nProfils >= 0 && S.nProfils <= MAXPROFILS; if (f) fclose(f);
	if (!ok) ok = reprend(MARQUE2, 16) || reprend(MARQUE, 8);
	if (!ok) { memset(&S, 0, sizeof S); S.marque = MARQUE3; S.musique = S.bruits = 1; S.vies = 3; S.cible = 10; S.diff = MOYEN; memset(S.choisis, 1, sizeof S.choisis); jetonsLit(); return; }
	for (int i = 0; i < MAXPROFILS; i++) { S.p[i].nom[sizeof S.p[i].nom - 1] = 0; Avatar *a = &S.p[i].av; a->corps %= NB_COULEURS; a->accent %= NB_COULEURS; a->forme %= NB_FORMES; a->yeux %= NB_YEUX; a->bouche %= NB_BOUCHES; a->chapeau %= NB_CHAPEAUX; a->extra %= NB_EXTRAS; a->motif %= NB_MOTIFS; }
	for (int i = 0; i < NB_MG; i++) S.r[i].nom[sizeof S.r[i].nom - 1] = 0;
	if (S.vies != 3 && S.vies != 5 && S.vies != 7) S.vies = 3;
	if (S.cible != 5 && S.cible != 10 && S.cible != 15) S.cible = 10;
	S.diff %= 3; S.regle &= 1; S.mode %= NB_MODES; for (int i = 0; i < 48; i++) S.opt[i] %= 5; if (S.reserve[0] == 1) { ReglesPlateau r; plateauPerso(&r); if (S.reserve[1] == 1 || S.reserve[1] > 4) S.reserve[1] = 0; memcpy(&r, S.reserve + 2, sizeof r); if (r.cases < 10 || r.cases > 120 || r.detours > 6 || r.objets > 4 || !r.avance || !r.recul || !r.fois || r.fois > 5 || !r.chaque || !r.mise) S.reserve[0] = 0; } S.defisNoms[sizeof S.defisNoms - 1] = 0; jetonsLit();
}
void sauveEcrit(void) { ecris(FIC, &S, sizeof S); }
static bool petit(int m) { return m == MG_DEGAINE || m == MG_CHRONO || m == MG_LABYRINTHE || m == MG_ESCARGOTS || m == MG_HAIES || m == MG_PAIRES || m == MG_PIRATAGE || m == MG_ZAPPEUR; }      // le plus petit gagne
bool recordMieux(int m, int v, int a) { return a == 0 || (petit(m) ? v < a : v > a); }
void secondes(char *b, int n, int ms) { int c = (ms + 5) / 10; snprintf(b, n, "%d,%02d s", c / 100, c % 100); }
void recordTexte(int m, int v, char *b, int n) {
	static const char *const U[NB_MG] = {"%d ms", "%d justes", "%d points", "%d ms", "%d victoires", "%d justes", "%d points", "%d m", "", "%d points", "%d points", "%d points", "%d sur 100", "%d sur 300", "%d cm", "%d cadeaux",
		"%d trains sur 6", "%d points", "%d sur 100", "%d %%", "%d ballons", "%d victoires", "%d points", "", "%d points", "", "niveau %d", "%d points", "%d points", "%d coups", "%d sur 100", "%d buts sur 5", "%d perles", "%d essais", "%d puzzles", "%d pièces", "%d séries", "%d sur 5", "%d ms"};
	if (!v) snprintf(b, n, "-"); else if (m == MG_LABYRINTHE || m == MG_ESCARGOTS || m == MG_HAIES) secondes(b, n, v); else snprintf(b, n, U[m], v);
}
