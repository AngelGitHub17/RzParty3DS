// Joue une vraie partie en ligne, sans écran, contre un serveur RzParty (http) : tests/enligne.sh
// enligne <adresse> cree <mini-jeu ou -1> <nom>  |  enligne <adresse> <CODE> <-> <nom>
#include "../source/ligne.h"
#include "../source/liaison.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
static uint32_t ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000 + t.tv_nsec / 1000000; }
int main(int c, char **v) {
	static Partie P; partieReglages(&P); uint32_t g = getpid(); ligneDebut(&P); bool cree = !strcmp(v[2], "cree"); int id = atoi(v[3]), coupe = c > 5 ? atoi(v[5]) : 0;
	P.regle = REGLE_SCORE; P.cible = 5; P.diff = FACILE; if (id >= 0) { memset(P.choisis, 0, sizeof P.choisis); P.choisis[id] = true; }
	if (cree) ligneCree(v[1], v[4], ""); else ligneRejoint(v[1], v[4], "", v[2]);
	uint32_t deb = ms(), der = 0, lance = 0; Etape prec = 99; int nb = 0, joues = 0, justes = 0, manches = 0; bool vuPodium = false, coupee = false, repris = false, relance = false;
	while (ms() - deb < 400000) {
		uint32_t t = ms(); ligneMaj(t); if (LG.info[0]) { printf("[%s] info : %s\n", v[4], LG.info); LG.info[0] = 0; }
		if (LG.etat == LG_RIEN) { printf("[%s] fini : %s\n", v[4], LG.erreur); return vuPodium ? 0 : 2; }
		if (LG.etat == LG_REPRISE) repris = true;
		if (LG.etat == LG_SALON && cree && P.enLigne) {
			if (!lance) { lance = t; printf("CODE %s\n", LG.code); fflush(stdout); ligneBot(0); ligneBot(1); }
			if (t - lance > 6000 && !nb) { nb = 1; assert(LG.chef && LG.compatible && P.moi >= 0 && P.n >= 3 && P.regle == REGLE_SCORE && P.cible == 5 && P.diff == FACILE); ligneLance(); }
		}
		if (LG.etat == LG_PARTIE) {
			int h = partieHumain(&P); Mini *m = &P.m;
			if (P.etape != prec) { prec = P.etape;
				if (P.etape == ET_REGLES) { manches++; if (h >= 0) lignePret(); }
				if (P.etape == ET_RESULTATS) { printf("[%s] manche %d %-9s", v[4], P.manche, IDS[m->id]); for (int i = 0; i < P.n; i++) printf("  %s %d (place %d, +%d, total %d)", P.j[i].nom, m->score[i], P.place[i] + 1, P.gain[i], P.j[i].score); puts(""); assert(P.place[P.moi] >= 0); if (h >= 0) justes += m->score[h]; }
				if (P.etape == ET_PODIUM) { vuPodium = true; int w = 0; for (int i = 0; i < P.n; i++) { w += P.gagnant[i]; if (P.gagnant[i]) printf("[%s] gagnant : %s\n", v[4], P.j[i].nom); } assert(w); if (cree && relance) { ligneSalon(); } else if (cree && id < 0) { relance = true; ligneRejoue(); } }
			}
			if (vuPodium && !relance && P.etape == ET_PODIUM && t - der > 1500) { ligneQuitte(); printf("[%s] %d manches, %d actions, points %d%s\n", v[4], manches, joues, justes, repris ? ", liaison reprise" : ""); lieFin(); return coupe && !repris ? 3 : 0; }
			if (coupe && !coupee && P.etape == ET_JEU && joues > 20) { coupee = true; lieFerme(); printf("[%s] coupure volontaire\n", v[4]); }
			if (P.etape == ET_JEU && h >= 0 && t - der > 80) { der = t; float x = hasard(&g); joues++;
				switch (m->id) {
					case MG_DEGAINE: if (m->phase == DEG_GO && x < .5f) ligneJoue(0); else joues--; break;
					case MG_CALCUL: if (x < .15f && m->q.texte[0]) { int a = 0, b = 0; char o[8] = ""; sscanf(m->q.texte, "%d %7s %d", &a, o, &b); ligneJoue(*o == '+' ? a + b : *o == '-' ? a - b : a * b); } break;
					case MG_COULEURS: if (x < .15f) ligneJoue(m->c.encre); break;
					case MG_TAUPES: for (int k = 0; k < MAXTAUPES; k++) if (m->taupes[k].on && m->t < m->taupes[k].a && !m->tapee[h][m->taupes[k].id]) { ligneJoue(m->taupes[k].trou); break; } break;
					case MG_CHRONO: if (m->phase == CH_COURSE && (int)(m->t - m->depart) > m->cible - 60) ligneJoue(0); break;
					case MG_TREMPLIN: if (m->phase == TR_COURSE && (int)(m->t - m->depart) > m->cible - 150) ligneJoue(0); break;
					case MG_ESCALIER: if (m->phase == ESC_CHOIX && x < .3f) ligneJoue(entier(&g, 1, 3)); break;
					case MG_GOBELETS: if (m->phase == GOB_CHOIX && x < .3f) { float z; ligneJoue((int)gobeletX(m, m->balle, &z)); } break;
				} }
		}
		usleep(8000);
	}
	printf("[%s] trop long\n", v[4]); return 4;
}
