// Joue des milliers de parties sans écran et vérifie les règles. « make test » sur PC.
#include "../source/moteur.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void bouge(Partie *P, uint32_t *g) {              // un humain qui appuie un peu n'importe quand
	int h = partieHumain(P); if (h < 0) return; Mini *m = &P->m;
	if (P->etape != ET_JEU) { if (hasard(g) < .05f) partieSuite(P); return; }
	if (m->id == MG_ESCALIER && m->phase == ESC_CACHE) { partieSuite(P); return; }
	if (m->id == MG_TRESOR && m->variante) { partieSuite(P); return; }
	if (JEUX2[m->id].joue) { if (hasard(g) < .06f) partieJoue(P, h, m->id == MG_BALLONS || m->id == MG_PERLES ? entier(g, 0, m->taupeId) : m->id == MG_TRI ? m->serie[entier(g, 0, 7)] : m->id == MG_ZAPPEUR ? m->mouv : m->id == MG_BAGUETTE ? entier(g, 0, 1000) : entier(g, 0, 15)); return; }
	if (hasard(g) < .02f) partieJoue(P, h, m->id == MG_CALCUL ? m->q.reponse : m->id == MG_COULEURS ? m->c.encre : m->id == MG_ESCALIER ? entier(g, 1, 3) : m->id == MG_LABYRINTHE ? entier(g, 0, 3) : entier(g, 0, 8));
}
int main(void) {
	uint32_t g = 42; int manches = 0, parMini[NB_MG] = {0}; double duree[NB_MG] = {0};
	for (int e = 0; e < 1500; e++) {
		Partie P; partieReglages(&P); P.alea = e + 1; int hum = e % 5, n = 2 + e % 7;
		for (int i = 0; i < n; i++) if (i < hum) partieAjoute(&P, "Moi", avatarHasard(&g), false, 0, i); else partieAjouteBot(&P);
		for (int a = 0; a < n; a++) for (int b = 0; b < a; b++) assert(!P.j[a].bot || strcmp(P.j[a].nom, P.j[b].nom));
		if (e % 4 == 3) { P.reseau = HOTE; P.moi = hum ? 0 : -1; } P.regle = e & 1; P.diff = e % 3; P.viesDepart = 3; if (e % 11 == 0) { memset(P.choisis, 0, sizeof P.choisis); P.choisis[e % NB_MG] = true; }
		partieLance(&P, e * 77 + 5); int k = 0, av = 0; uint32_t deb = 0; Etape prec = 99;
		while (P.etape != ET_PODIUM) {
			bouge(&P, &g); partieAvance(&P, 16); assert(++k < 6000000);
			if (P.reseau && k == 4000 && hum > 1) partieDevientBot(&P, 1);
			partieVue(&P);
			if (P.etape != prec) {
				if (P.etape == ET_JEU) deb = P.t;
				if (prec == ET_JEU) duree[P.m.id] += P.t - deb;
				if (P.etape == ET_RESULTATS) { manches++; parMini[P.m.id]++; int prem = 0, perd = 0, part = 0; assert(P.manche == av + 1); av = P.manche;
					for (int i = 0; i < P.n; i++) if (P.participe[i]) { part++; assert(P.place[i] >= 0 && P.place[i] < P.n); prem += P.place[i] == 0; perd += P.gain[i] < 0;
						for (int z = 0; z < P.n; z++) if (P.participe[z]) assert((P.place[i] < P.place[z]) == (P.m.pts[i] > P.m.pts[z] || (P.m.pts[i] == P.m.pts[z] && P.m.pts[i] && P.m.dep[i] < P.m.dep[z]))); }
					assert(prem >= 1 && part >= 2); if (P.regle == REGLE_VIES) assert(perd < part && (prem == part || perd > 0)); }
				if (P.etape == ET_JEU && P.nHum > 1 && !ensemble(P.m.id) && !P.reseau) { int h = 0; for (int i = 0; i < P.n; i++) h += P.m.joue[i] && !P.j[i].bot; assert(h == 1); }
				prec = P.etape; }
		}
		int gag = 0; for (int i = 0; i < P.n; i++) { gag += P.gagnant[i]; assert(P.gagnant[i] == (P.rang[i] == 0)); } assert(gag >= 1);
	}
	int mauvais = 0;
	// Les bots deviennent meilleurs avec la difficulté
	for (int id = 0; id < NB_MG; id++) if (id != MG_ESCALIER && id != MG_BOMBE && id != MG_TRESOR && id != MG_OMBRES && id != MG_MOUTON && id != MG_VISAGE && id != MG_ZAPPEUR) { double s[3] = {0};
		for (int d = 0; d < 3; d++) for (int e = 0; e < 150; e++) { Partie P; partieReglages(&P); P.diff = d; memset(P.choisis, 0, sizeof P.choisis); P.choisis[id] = true; P.alea = e + 9; for (int i = 0; i < 4; i++) partieAjouteBot(&P);
			partieLance(&P, e + 1); while (P.etape != ET_RESULTATS) partieAvance(&P, 16); for (int i = 0; i < 4; i++) s[d] += P.m.pts[i] / 600; }
		printf("%-20s facile %8.1f  moyen %8.1f  difficile %8.1f   durée moyenne %4.0f s\n", FICHES[id].nom, s[0], s[1], s[2], duree[id] / parMini[id] / 1000); fflush(stdout); if (s[0] >= s[2]) puts("   ^ les bots difficiles ne sont pas meilleurs"), mauvais++; }
	assert(!mauvais); printf("Escalier secret : %.0f s\n%d manches vérifiées, tout est bon.\n", duree[MG_ESCALIER] / parMini[MG_ESCALIER] / 1000, manches); return 0;
}
