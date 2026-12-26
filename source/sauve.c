#include "appli.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#define MARQUE 0x315A5231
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
void sauveLit(void) {
	FILE *f = fopen(FIC, "rb"); bool ok = f && fread(&S, sizeof S, 1, f) == 1 && S.marque == MARQUE && S.nProfils >= 0 && S.nProfils <= MAXPROFILS; if (f) fclose(f);
	if (!ok) { memset(&S, 0, sizeof S); S.marque = MARQUE; S.musique = S.bruits = 1; S.vies = 3; S.cible = 10; S.diff = MOYEN; memset(S.choisis, 1, sizeof S.choisis); jetonsLit(); return; }
	for (int i = 0; i < MAXPROFILS; i++) { S.p[i].nom[sizeof S.p[i].nom - 1] = 0; Avatar *a = &S.p[i].av; a->corps %= NB_COULEURS; a->accent %= NB_COULEURS; a->forme %= NB_FORMES; a->yeux %= NB_YEUX; a->bouche %= NB_BOUCHES; a->chapeau %= NB_CHAPEAUX; a->extra %= NB_EXTRAS; a->motif %= NB_MOTIFS; }
	for (int i = 0; i < NB_MG; i++) S.r[i].nom[sizeof S.r[i].nom - 1] = 0;
	if (S.vies != 3 && S.vies != 5 && S.vies != 7) S.vies = 3;
	if (S.cible != 5 && S.cible != 10 && S.cible != 15) S.cible = 10;
	S.diff %= 3; S.regle &= 1; jetonsLit();
}
void sauveEcrit(void) { ecris(FIC, &S, sizeof S); }
bool recordMieux(int m, int v, int a) { return a == 0 || (m == MG_DEGAINE || m == MG_CHRONO ? v < a : v > a); }
void secondes(char *b, int n, int ms) { int c = (ms + 5) / 10; snprintf(b, n, "%d,%02d s", c / 100, c % 100); }
void recordTexte(int m, int v, char *b, int n) {
	if (!v) snprintf(b, n, "-");
	else if (m == MG_DEGAINE || m == MG_CHRONO) snprintf(b, n, "%d ms", v);
	else snprintf(b, n, m == MG_TREMPLIN ? "%d m" : m == MG_TAUPES || m == MG_GOBELETS ? "%d points" : m == MG_ESCALIER ? "%d victoires" : "%d justes", v);
}
