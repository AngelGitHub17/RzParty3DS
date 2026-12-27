#include "appli.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#define MARQUE 0x315A5231           // enligne.bin, et sauvegarde.bin jusqu'à la 0.2 (8 mini-jeux)
#define MARQUE2 0x325A5231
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
typedef struct { uint32_t marque; int32_t nProfils; Profil p[MAXPROFILS]; Record r[8]; uint8_t musique, bruits, regle, vies, cible, diff, choisis[8]; } Ancienne;
static bool reprend(void) {                   // sauvegarde d'une version à 8 mini-jeux : on garde tout, les nouveaux jeux sont cochés
	Ancienne a; FILE *f = fopen(FIC, "rb"); bool ok = f && fread(&a, sizeof a, 1, f) == 1 && a.marque == MARQUE; if (f) fclose(f);
	if (!ok) return false;
	memset(&S, 0, sizeof S); S.marque = MARQUE2; S.nProfils = a.nProfils; memcpy(S.p, a.p, sizeof a.p); memcpy(S.r, a.r, sizeof a.r); S.musique = a.musique; S.bruits = a.bruits; S.regle = a.regle; S.vies = a.vies; S.cible = a.cible; S.diff = a.diff; memset(S.choisis, 1, sizeof S.choisis); memcpy(S.choisis, a.choisis, 8);
	return S.nProfils >= 0 && S.nProfils <= MAXPROFILS;
}
void sauveLit(void) {
	FILE *f = fopen(FIC, "rb"); bool ok = f && fread(&S, sizeof S, 1, f) == 1 && S.marque == MARQUE2 && S.nProfils >= 0 && S.nProfils <= MAXPROFILS; if (f) fclose(f);
	if (!ok) ok = reprend();
	if (!ok) { memset(&S, 0, sizeof S); S.marque = MARQUE2; S.musique = S.bruits = 1; S.vies = 3; S.cible = 10; S.diff = MOYEN; memset(S.choisis, 1, sizeof S.choisis); jetonsLit(); return; }
	for (int i = 0; i < MAXPROFILS; i++) { S.p[i].nom[sizeof S.p[i].nom - 1] = 0; Avatar *a = &S.p[i].av; a->corps %= NB_COULEURS; a->accent %= NB_COULEURS; a->forme %= NB_FORMES; a->yeux %= NB_YEUX; a->bouche %= NB_BOUCHES; a->chapeau %= NB_CHAPEAUX; a->extra %= NB_EXTRAS; a->motif %= NB_MOTIFS; }
	for (int i = 0; i < NB_MG; i++) S.r[i].nom[sizeof S.r[i].nom - 1] = 0;
	if (S.vies != 3 && S.vies != 5 && S.vies != 7) S.vies = 3;
	if (S.cible != 5 && S.cible != 10 && S.cible != 15) S.cible = 10;
	S.diff %= 3; S.regle &= 1; jetonsLit();
}
void sauveEcrit(void) { ecris(FIC, &S, sizeof S); }
static bool petit(int m) { return m == MG_DEGAINE || m == MG_CHRONO || m == MG_LABYRINTHE; }      // le plus petit gagne
bool recordMieux(int m, int v, int a) { return a == 0 || (petit(m) ? v < a : v > a); }
void secondes(char *b, int n, int ms) { int c = (ms + 5) / 10; snprintf(b, n, "%d,%02d s", c / 100, c % 100); }
void recordTexte(int m, int v, char *b, int n) {
	static const char *const U[NB_MG] = {"%d ms", "%d justes", "%d points", "%d ms", "%d victoires", "%d justes", "%d points", "%d m", "", "%d points", "%d points", "%d points", "%d sur 100", "%d sur 300", "%d cm", "%d cadeaux"};
	if (!v) snprintf(b, n, "-"); else if (m == MG_LABYRINTHE) secondes(b, n, v); else snprintf(b, n, U[m], v);
}
