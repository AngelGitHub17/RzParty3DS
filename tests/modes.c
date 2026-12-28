// Des centaines de parties de chaque mode, sans écran : elles se finissent toutes et les comptes sont bons.
#include "../source/moteur.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "table.h"
int main(void) {
	uint32_t g = 5; double duree[NB_MODES] = {0}, minis[NB_MODES] = {0}; int nb[NB_MODES] = {0};
	for (int mo = 1; mo < NB_MODES; mo++) for (int e = 0; e < 240; e++) {
		static Partie P; partieReglages(&P); P.alea = e * 31 + mo; int n = 2 + e % 7, hum = e / 7 % (n + 1); for (int i = 0; i < n; i++) if (i < hum) partieAjoute(&P, "Moi", avatarHasard(&g), false, 0, i); else partieAjouteBot(&P);
		P.mode = mo; P.opt[mo] = e % 3; if (!modeOption(&P)) P.opt[mo] = 0; P.diff = e % 3; if (modeManque(&P) || ((mo == MO_SOLO || mo == MO_DEFIS) && !hum)) continue; if (e % 4 == 3) { P.reseau = HOTE; P.moi = hum ? 0 : -1; }
		partieLance(&P, e * 77 + 5); int k = 0, medailles = 0; Etape prec = 99; int pas = -1;
		while (P.etape != ET_PODIUM) {
			partieVue(&P); int h = P.reseau ? (hum ? entier(&g, 0, hum - 1) : -1) : partieHumain(&P); if (h >= 0 && P.j[h].bot) h = -1;
			if (P.etape == ET_TABLE) { int v = hasard(&g) < .02f ? tableIdee(&P, h, &g) : -99; if (v != -99) tableJoue(&P, h, v); }
			else if (P.etape == ET_JEU) { if ((P.m.id == MG_ESCALIER && P.m.phase == ESC_CACHE) || (P.m.id == MG_TRESOR && P.m.variante)) partieSuite(&P); else if (h >= 0 && hasard(&g) < .03f) partieJoue(&P, h, entier(&g, 0, 9)); }
			else if (h >= 0 && hasard(&g) < .05f) partieSuite(&P);
			if (P.reseau && k == 5000 && hum > 1) partieDevientBot(&P, 1);
			partieAvance(&P, 16); if (++k > 3000000) { printf("bloqué : mode %d essai %d, étape %d, table %d aQui %d, mini %d phase %d, n %d hum %d reseau %d nHum %d\n", mo, e, P.etape, P.tb.phase, P.tb.aQui, P.m.id, P.m.phase, n, hum, P.reseau, P.nHum); return 1; } Table *t = &P.tb;
			if (mo == MO_ROUE && P.etape == ET_TABLE && t->phase == RO_LANCE && pas != t->pas) { pas = t->pas; medailles = t->valeur; for (int i = 0; i < n; i++) { assert(P.j[i].score >= 0); medailles += P.j[i].score; } assert(medailles >= 1000); }
			if (mo == MO_PLATEAU) for (int i = 0; i < n; i++) assert(P.pl.pos[i] < P.pl.nc && P.j[i].score >= 0 && P.pl.trace[i][P.pl.nTrace[i] - 1] == P.pl.pos[i]);
			if (mo == MO_BATAILLE) assert(t->valeur <= modeOption(&P) && t->valeur >= -modeOption(&P));
			if (P.etape != prec) { if (P.etape == ET_RESULTATS) minis[mo]++; prec = P.etape; }
		}
		int gag = 0; for (int i = 0; i < n; i++) { gag += P.gagnant[i]; assert(P.gagnant[i] == (P.rang[i] == 0)); } assert(gag);
		if (mo == MO_SOLO) for (int i = 0; i < hum; i++) assert(P.j[i].score <= modeOption(&P) && (P.j[i].vies == 0 || P.j[i].score == modeOption(&P) || P.reseau));
		if (mo == MO_PAIRES) { int s = 0; for (int i = 0; i < n; i++) s += P.j[i].score; assert(s <= 12); } if (mo == MO_LOTO) { bool l = false; for (int i = 0; i < n; i++) l |= ligneFaite(P.tb.coche[i], NULL); assert(l || !P.tb.nSac); }
		if (mo == MO_PLATEAU) { assert(P.pl.nf >= 2 && P.pl.nc < CASES && gag == 1); for (int i = 0; i < P.pl.nc; i++) assert(P.pl.dist[i] < 200 && (i == P.pl.fin || P.pl.c[i].nb)); }
		if (mo == MO_TICTAC) { int s = 0; for (int i = 0; i < n; i++) s += P.j[i].score; assert(s == modeOption(&P)); }
		duree[mo] += P.t; nb[mo]++;
	}
	for (int mo = 1; mo < NB_MODES; mo++) printf("%-20s %3d parties, %4.1f min en moyenne, %4.1f mini-jeux\n", MODES[mo].nom, nb[mo], duree[mo] / nb[mo] / 60000, minis[mo] / nb[mo]); puts("Modes : tout est bon."); return 0;
}
