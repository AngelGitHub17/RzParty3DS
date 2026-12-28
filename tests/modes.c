// Des centaines de parties de chaque mode, sans écran : elles se finissent toutes et les comptes sont bons.
#include "../source/moteur.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table.h"
int main(int argc, char **argv) {
	uint32_t g = 5; double duree[NB_MODES] = {0}, minis[NB_MODES] = {0}; int nb[NB_MODES] = {0}, bateaux[2] = {0};
	for (int mo = argc > 1 ? atoi(argv[1]) : 1; mo < (argc > 1 ? atoi(argv[1]) + 1 : NB_MODES); mo++) for (int e = 0; e < 240; e++) {
		static Partie P; partieReglages(&P); P.alea = e * 31 + mo; if (mo == MO_PLATEAU && e % 2) P.equipes = 2 + e % 3; if (mo == MO_PLATEAU && e % 5 == 4) { P.rp.perso = true; P.rp.cases = 10 + e % 100; P.rp.detours = e % 7; P.rp.objets = e % 5; P.rp.chaque = 1 + e % 3; P.rp.limite = e % 3 * 9; P.rp.fois = 1 + e % 4; P.rp.final = e & 4; P.rp.doubles = e & 8; P.rp.pieces = e % 40; } int n = 2 + e % 7, hum = e / 7 % (n + 1); for (int i = 0; i < n; i++) if (i < hum) partieAjoute(&P, "Moi", avatarHasard(&g), false, 0, i); else partieAjouteBot(&P);
		P.mode = mo; P.opt[mo] = e % 5; if (!modeOption(&P)) P.opt[mo] = 0; P.diff = e % 3; if (mo == MO_CRIS || mo == MO_CACHE) { P.reseau = HOTE; P.moi = 0; } if (modeManque(&P) || ((mo == MO_SOLO || mo == MO_DEFIS) && !hum)) continue; if (e % 4 == 3) { P.reseau = HOTE; P.moi = hum ? 0 : -1; }
		partieLance(&P, e * 77 + 5); int k = 0, medailles = 0; Etape prec = 99; int pas = -1;
		while (P.etape != ET_PODIUM) {
			partieVue(&P); int h = P.reseau ? (hum ? entier(&g, 0, hum - 1) : -1) : partieHumain(&P); if (h >= 0 && P.j[h].bot) h = -1;
			if (P.etape == ET_TABLE) { int v = hasard(&g) < .02f ? tableIdee(&P, h, &g) : -99; if (v == -98) { char w[TEXTE]; int q = h; if (mo == MO_DESSIN && h == P.tb.vedette) q = 0; tableMot(&P, q, &g, w, TEXTE); tableEcrit(&P, q, w); } else if (v == -97) { if (hasard(&g) < .1f) tableEncre(&P, h, -1, encreAnnule(&P.x.de.e)); else for (int z = 0; z < 6; z++) tableEncre(&P, h, P.x.de.e.n, z ? entier(&g, 0, 200) | entier(&g, 0, 150) << 8 | entier(&g, 0, 200) << 16 | (uint32_t)entier(&g, 0, 150) << 24 : 255 | 0x13 << 8 | 0xFEFE0000); if (!P.reseau && hasard(&g) < .04f) tableJoue(&P, h, 100 + entier(&g, 0, n - 1)); } else if (v != -99) tableJoue(&P, h, v); if (!P.reseau && mo == MO_MOTS && hasard(&g) < .0005f) tableJoue(&P, P.tb.aQui, 21); }
			else if (P.etape == ET_JEU) { if ((P.m.id == MG_ESCALIER && P.m.phase == ESC_CACHE) || (P.m.id == MG_TRESOR && P.m.variante)) partieSuite(&P); else if (h >= 0 && hasard(&g) < .03f) partieJoue(&P, h, entier(&g, 0, 9)); }
			else if (h >= 0 && hasard(&g) < .05f) partieSuite(&P);
			if (P.reseau && k == 5000 && hum > 1 + (mo == MO_CRIS || mo == MO_CACHE)) partieDevientBot(&P, 1);
			partieAvance(&P, 16); if (++k > 3000000) { printf("bloqué : mode %d essai %d, étape %d, table %d aQui %d, mini %d phase %d, n %d hum %d reseau %d nHum %d\n", mo, e, P.etape, P.tb.phase, P.tb.aQui, P.m.id, P.m.phase, n, hum, P.reseau, P.nHum); return 1; } Table *t = &P.tb;
			if (mo == MO_ROUE && P.etape == ET_TABLE && t->phase == RO_LANCE && pas != t->pas) { pas = t->pas; medailles = t->valeur; for (int i = 0; i < n; i++) { assert(P.j[i].score >= 0); medailles += P.j[i].score; } assert(medailles >= 1000); }
			if (mo == MO_PLATEAU) for (int i = 0; i < n; i++) { for (int k = 0; k < i; k++) if (memeEquipe(&P, i, k)) assert(P.j[i].score == P.j[k].score); assert(P.pl.pos[i] < P.pl.nc && P.j[i].score >= 0 && P.pl.trace[i][P.pl.nTrace[i] - 1] == P.pl.pos[i]); }
			if (mo == MO_BATAILLE) assert(t->valeur <= modeOption(&P) && t->valeur >= -modeOption(&P));
			if (P.etape != prec) { if (P.etape == ET_RESULTATS) minis[mo]++; prec = P.etape; }
		}
		if (mo == MO_VOYAGE) for (int i = 0; i < n; i++) assert(P.x.vo.pieces[i] >= 0 && P.x.vo.pos[i] < NB_GLOBE && P.x.vo.nMain[i] <= 4 && P.j[i].score == P.x.vo.nPhotos[i]);
		if (mo == MO_ILE) { int som = 0; for (int i = 0; i < n; i++) { assert(P.x.il.pos[i] <= SOMMET); som += P.x.il.pos[i] == SOMMET; } assert(som || P.tb.tour >= 60); } if (mo == MO_KERMESSE) for (int i = 0; i < n; i++) assert(P.x.ke.caisse[i] >= 0 && P.j[i].score == kFortune(&P.x.ke, i)); if (mo == MO_TRIOS) for (int i = 0; i < n; i++) assert(P.j[i].score >= 0);
		if (mo == MO_AMITIE) for (int i = 0; i < n; i++) assert(P.j[i].score >= 0 && P.j[i].score <= 100); if (mo == MO_BATEAU) { bateaux[P.x.ba.gagne]++; assert(P.x.ba.gagne == !P.perdu); }
		int gag = 0; for (int i = 0; i < n; i++) { gag += P.gagnant[i]; assert(P.perdu || P.gagnant[i] == (P.rang[i] == 0)); } assert(gag || P.perdu);
		if (mo == MO_SOLO) for (int i = 0; i < hum; i++) assert(P.j[i].score <= modeOption(&P) && (P.j[i].vies == 0 || P.j[i].score == modeOption(&P) || P.reseau));
		if (mo == MO_PAIRES) { int s = 0; for (int i = 0; i < n; i++) s += P.j[i].score; assert(s <= 12); } if (mo == MO_LOTO) { bool l = false; for (int i = 0; i < n; i++) l |= ligneFaite(P.tb.coche[i], NULL); assert(l || !P.tb.nSac); }
		if (mo == MO_PLATEAU) { assert((P.rp.perso || P.pl.nf >= 2) && P.pl.nc < CASES && (gag >= 1)); for (int i = 0; i < P.pl.nc; i++) assert(P.pl.dist[i] < 200 && (i == P.pl.fin || P.pl.c[i].nb)); }
		if (mo == MO_TICTAC) { int s = 0; for (int i = 0; i < n; i++) s += P.j[i].score; assert(s == modeOption(&P)); }
		duree[mo] += P.t; nb[mo]++;
	}
	for (int mo = 1; mo < NB_MODES; mo++) if (nb[mo]) printf("%-20s %3d parties, %4.1f min en moyenne, %4.1f mini-jeux\n", MODES[mo].nom, nb[mo], duree[mo] / nb[mo] / 60000, minis[mo] / nb[mo]); printf("Bateau : %d arrivés, %d chavirés\n", bateaux[1], bateaux[0]); puts("Modes : tout est bon."); return 0;
}
