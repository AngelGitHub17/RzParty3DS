// Joue une vraie partie en ligne, sans écran, contre un serveur RzParty (http) : tests/enligne.sh
// enligne <adresse> cree <mini-jeu ou -1> <nom>  |  enligne <adresse> <CODE> <-> <nom>
#include <string.h>
#include <stdio.h>
#include "../source/ligne.h"
#include "../source/liaison.h"
#include <assert.h>
#include "table.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
static uint32_t ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000 + t.tv_nsec / 1000000; }
int main(int c, char **v) {
	static Partie P; partieReglages(&P); uint32_t g = getpid(); ligneDebut(&P); bool cree = !strcmp(v[2], "cree"); int id = atoi(v[3]), coupe = c > 5 ? atoi(v[5]) : 0;
	P.regle = REGLE_SCORE; P.cible = 5; P.diff = FACILE; if (id >= 0) { memset(P.choisis, 0, sizeof P.choisis); P.choisis[id] = true; }
	int mode = getenv("MODE") ? atoi(getenv("MODE")) : 0; if (mode) { P.mode = mode; if (mode == MO_PLATEAU && getenv("EQUIPES")) { P.equipes = atoi(getenv("EQUIPES")); P.rp.perso = true; P.rp.cases = 24; P.rp.pieces = 12; P.rp.objets = 4; } memset(P.choisis, 1, sizeof P.choisis); } int nTable = 0;
	if (cree) ligneCree(v[1], v[4], ""); else ligneRejoint(v[1], v[4], "", v[2]);
	uint32_t deb = ms(), der = 0, lance = 0; Etape prec = 99; int nb = 0, joues = 0, justes = 0, manches = 0; bool soiree = false, vuPodium = false, coupee = false, repris = false, relance = false;
	while (ms() - deb < 2900000) {
		uint32_t t = ms(); ligneMaj(t); if (LG.info[0]) { printf("[%s] info : %s\n", v[4], LG.info); LG.info[0] = 0; }
		if (LG.etat == LG_RIEN) { printf("[%s] fini : %s\n", v[4], LG.erreur); return vuPodium ? 0 : 2; }
		if (LG.etat == LG_REPRISE) repris = true;
		if (LG.etat == LG_SALON && cree && P.enLigne) {
			if (!lance) { lance = t; printf("CODE %s\n", LG.code); fflush(stdout); ligneBot(0); ligneBot(1); }
			if (t - lance > 6000 && !nb) { nb = 1; assert(LG.chef && LG.compatible && P.moi >= 0 && P.n >= 3 && P.regle == REGLE_SCORE && P.cible == 5 && (int)P.mode == mode && P.diff == FACILE); if (getenv("EQUIPES")) assert(P.equipes == atoi(getenv("EQUIPES")) && P.rp.perso && P.rp.cases == 24 && P.rp.objets == 4 && P.rp.pieces == 12); if (getenv("SOIREE")) { uint8_t m[3] = {MO_QUIZ, MO_MOTS, MO_AMITIE}; m[2] = MO_TICTAC; ligneSoiree(3, m, true); soiree = true; } else ligneLance(); }
		}
		if (LG.etat == LG_PARTIE) {
			int h = partieHumain(&P); Mini *m = &P.m;
			if (P.etape == ET_TABLE) { static int pas = -1; assert(!LG.autre); if (pas != P.tb.pas) { pas = P.tb.pas; nTable++; if (P.mode == MO_DESSIN && P.tb.phase == DE_REVELE) { Encre *e = &P.x.de.e; long sx = 0, sy = 0; int tr = 0, n = 0; for (int q = 0; q < e->n; q++) if (e->p[q][0] == 255) tr++; else { sx += e->p[q][0]; sy += e->p[q][1]; n++; } printf("[%s] dessin %d : %s, %d traits, %d points, centre %.1f %.1f\n", v[4], P.tb.tour, P.x.de.mot, tr, n, n ? (double)sx / n : 0, n ? (double)sy / n : 0); } if (getenv("DIRE")) printf("[%s] table phase %d aQui %d tour %d valeur %d segment %d tire %d\n", v[4], P.tb.phase, P.tb.aQui, P.tb.tour, P.tb.valeur, P.tb.segment, P.tb.tire); } if (t - der > 60) { der = t; int k = hasard(&g) < .1f ? tableIdee(&P, h, &g) : -99; if (k == -98) { char w[TEXTE]; if (hasard(&g) < .4f) { tableMot(&P, h, &g, w, TEXTE); ligneEcrit(w); joues++; } } else if (k == -97) { for (int z = 0; z < 5; z++) if (hasard(&g) < .02f) ligneEncre(-1, encreAnnule(&P.x.de.e)); else { int tr = 0; for (int q = P.x.de.e.n - 1; q >= 0 && P.x.de.e.p[q][0] != 255; q--) tr++; ligneEncre(P.x.de.e.n, tr > 40 || !P.x.de.e.n || hasard(&g) < .03f ? (int)(255 | 0x13 << 8 | 0xFEFE0000u) : (int)(entier(&g, 0, 200) | entier(&g, 0, 150) << 8 | entier(&g, 0, 200) << 16 | (uint32_t)entier(&g, 0, 150) << 24)); } joues++; } else if (k != -99 && k != PASSER && !(P.mode == MO_LOTO && P.tb.phase == LO_TIRAGE && P.tb.grille[h][k & 15] != P.tb.tire)) { ligneJoue(k); joues++; } } }
			if (P.etape != prec) { prec = P.etape;
				if (P.etape == ET_REGLES) { manches++; if (h >= 0) lignePret(); }
				if (P.etape == ET_RESULTATS) { printf("[%s] manche %d %-11s", v[4], P.manche, IDS[m->id]); for (int i = 0; i < P.n; i++) printf("  %s %d (place %d, +%d, total %d)", P.j[i].nom, m->score[i], P.place[i] + 1, P.gain[i], P.j[i].score); puts(""); if (h >= 0) assert(P.place[P.moi] >= 0); if (h >= 0) justes += m->score[h]; }
				if (P.etape == ET_PODIUM && soiree && !P.so.finie) { assert(P.so.actif && P.so.comptee); printf("[%s] soirée : étape %d sur %d, points", v[4], P.so.etape + 1, P.so.n); for (int i = 0; i < P.n; i++) printf(" %d (+%d)", P.so.points[i], P.so.gains[i]); puts(""); ligneSoireeSuite(); } else if (P.etape == ET_PODIUM) { if (soiree) { printf("[%s] soirée finie :", v[4]); for (int i = 0; i < P.n; i++) printf(" %d", P.so.points[i]); puts(""); } vuPodium = true; int w = 0; for (int i = 0; i < P.n; i++) { w += P.gagnant[i]; if (P.gagnant[i]) printf("[%s] gagnant : %s\n", v[4], P.j[i].nom); } assert(w || P.perdu); if (cree && relance) { ligneSalon(); } else if (cree && id < 0) { relance = true; ligneRejoue(); } }
			}
			if (vuPodium && !relance && P.etape == ET_PODIUM && t - der > 1500) { ligneQuitte(); printf("[%s] %d étapes de table, %d manches, %d actions, points %d%s\n", v[4], nTable, manches, joues, justes, repris ? ", liaison reprise" : ""); lieFin(); return coupe && !repris ? 3 : 0; }
			if (coupe && !coupee && P.etape == ET_JEU && joues > 20) { coupee = true; lieFerme(); printf("[%s] coupure volontaire\n", v[4]); }
			if (P.etape == ET_JEU && h >= 0 && t - der > (m->id == MG_CADEAUX || m->id == MG_RESSORT || m->id > MG_CADEAUX ? 14 : 100)) { der = t; float x = hasard(&g); joues++;
				static Avatar vise; int t = m->t - m->depart, rep = m->reponse; if (m->id == MG_VISAGE) { if (m->phase == J_AVANT) vise = m->foule[0]; for (int k = 0; k < 12; k++) if (!memcmp(&vise, &m->foule[k], sizeof vise)) rep = k; } if (m->id == MG_OMBRES) for (int k = 0; k < 4; k++) if (m->props[k] == m->demande) rep = k;
				if (m->id == MG_VISAGE || m->id == MG_OMBRES) { if (m->phase == J_JEU && x < .02f) ligneJoue(rep); continue; }
				if (m->id == MG_ZAPPEUR) { if (m->phase == J_JEU && m->demande == m->reponse && m->t > m->mouvA + 250) ligneJoue(m->mouv); continue; }
				if (m->id == MG_PUZZLE) { for (int k = 0; k < 4 && x < .02f; k++) if (!memcmp(m->carte.choix[k], m->carte.gauche, sizeof m->carte.gauche)) { ligneJoue(k); break; } continue; }
				if (m->id == MG_BAGUETTE && m->phase == J_JEU && !m->large) puts("baguette ?");
#define JOUE(v) ligneJoue(v)
#define DE(a, b) entier(&g, a, b)
				switch (m->id) {
#include "joueur2.h"

					case MG_DEGAINE: if (m->phase == DEG_GO && x < .5f) ligneJoue(0); else joues--; break;
					case MG_CALCUL: if (x < .15f && m->q.texte[0]) { int a = 0, b = 0; char o[8] = ""; sscanf(m->q.texte, "%d %7s %d", &a, o, &b); ligneJoue(*o == '+' ? a + b : *o == '-' ? a - b : a * b); } break;
					case MG_COULEURS: if (x < .15f) ligneJoue(m->c.encre); break;
					case MG_TAUPES: for (int k = 0; k < MAXTAUPES; k++) if (m->taupes[k].on && m->t < m->taupes[k].a && !m->tapee[h][m->taupes[k].id]) { ligneJoue(m->taupes[k].trou); break; } break;
					case MG_CHRONO: if (m->phase == CH_COURSE && (int)(m->t - m->depart) > m->cible - 60) ligneJoue(0); break;
					case MG_TREMPLIN: if (m->phase == TR_COURSE && (int)(m->t - m->depart) > m->cible - 150) ligneJoue(0); break;
					case MG_LIANE: if (m->phase == TR_COURSE && (int)(m->t - m->depart) > m->cible * 1.125f - 40) ligneJoue(0); break;
					case MG_PHOTO: if (m->phase == TR_COURSE && (int)(m->t - m->depart) > m->pic - 40) ligneJoue(0); break;
					case MG_RESSORT: if (m->phase == TR_COURSE && m->t - m->depart > 2500 && ressortHaut(m, m->t - m->depart) > .9f) ligneJoue(0); break;
					case MG_LABYRINTHE: { int q = m->py[h] * LAB + m->px[h]; static const int D[4] = {-LAB, 1, LAB, -1}; for (int d = 0; d < 4; d++) if (m->cases[q] >> d & 1 && m->dist[q + D[d]] < m->dist[q]) { ligneJoue(d); break; } break; }
					case MG_COUPDOEIL: if (m->phase == CO_REPOND && x < .3f) { int q = 0; for (int k = 0; k < m->nFormes; k++) q += m->formes[k].genre == m->demande; ligneJoue(q); } break;
					case MG_VAETVIENT: if (m->phase == CO_REPOND && x < .3f) ligneJoue(m->dedans); break;
					case MG_BANDITS: for (int k = 0; k < MAXTAUPES; k++) if (m->taupes[k].on && !m->taupes[k].doree && m->t < m->taupes[k].a) ligneJoue(m->taupes[k].trou); break;
					case MG_CADEAUX: { Tour *u = &m->tours[h]; if (!u->fini && m->t > u->nait + 300 && abs(cadeauCentre(u->nb, m->t - u->nait) - (u->b[u->nb][0] + u->b[u->nb][1]) / 2) < 40) ligneJoue(0); break; }
					case MG_ESCALIER: if (m->phase == ESC_CHOIX && x < .3f) ligneJoue(entier(&g, 1, 3)); break;
					case MG_GOBELETS: if (m->phase == GOB_CHOIX && x < .3f) { float z; ligneJoue((int)gobeletX(m, m->balle, &z)); } break;
				} }
		}
		usleep(8000);
	}
	printf("[%s] trop long\n", v[4]); return 4;
}
