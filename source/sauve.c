#include "appli.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#define MARQUE 0x315A5231
#define FIC "sdmc:/3ds/RzParty/sauvegarde.bin"
Sauvegarde S;
void sauveLit(void) {
	FILE *f = fopen(FIC, "rb"); bool ok = f && fread(&S, sizeof S, 1, f) == 1 && S.marque == MARQUE && S.nProfils >= 0 && S.nProfils <= MAXPROFILS; if (f) fclose(f);
	if (!ok) { memset(&S, 0, sizeof S); S.marque = MARQUE; S.musique = S.bruits = 1; S.vies = 3; S.cible = 10; S.diff = MOYEN; memset(S.choisis, 1, sizeof S.choisis); return; }
	for (int i = 0; i < MAXPROFILS; i++) { S.p[i].nom[sizeof S.p[i].nom - 1] = 0; Avatar *a = &S.p[i].av; a->corps %= NB_COULEURS; a->accent %= NB_COULEURS; a->forme %= NB_FORMES; a->yeux %= NB_YEUX; a->bouche %= NB_BOUCHES; a->chapeau %= NB_CHAPEAUX; a->extra %= NB_EXTRAS; a->motif %= NB_MOTIFS; }
	for (int i = 0; i < NB_MG; i++) S.r[i].nom[sizeof S.r[i].nom - 1] = 0;
	if (S.vies != 3 && S.vies != 5 && S.vies != 7) S.vies = 3;
	if (S.cible != 5 && S.cible != 10 && S.cible != 15) S.cible = 10;
	S.diff %= 3; S.regle &= 1;
}
void sauveEcrit(void) {                          // écrit à côté puis remplace : une coupure ne perd rien
	mkdir("sdmc:/3ds", 0777); mkdir("sdmc:/3ds/RzParty", 0777); FILE *f = fopen(FIC ".tmp", "wb"); if (!f) return;
	bool ok = fwrite(&S, sizeof S, 1, f) == 1; ok &= fclose(f) == 0; if (ok) { remove(FIC); rename(FIC ".tmp", FIC); }
}
bool recordMieux(int m, int v, int a) { return a == 0 || (m == MG_DEGAINE || m == MG_CHRONO ? v < a : v > a); }
void secondes(char *b, int n, int ms) { int c = (ms + 5) / 10; snprintf(b, n, "%d,%02d s", c / 100, c % 100); }
void recordTexte(int m, int v, char *b, int n) {
	if (!v) snprintf(b, n, "-");
	else if (m == MG_DEGAINE || m == MG_CHRONO) snprintf(b, n, "%d ms", v);
	else snprintf(b, n, m == MG_TREMPLIN ? "%d m" : m == MG_TAUPES || m == MG_GOBELETS ? "%d points" : m == MG_ESCALIER ? "%d victoires" : "%d justes", v);
}
