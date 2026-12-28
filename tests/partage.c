// Plusieurs consoles simulées dans le même programme : paquets perdus, en retard et dans le désordre. Vérifie que tout le monde voit la même partie.
#include "../source/partage.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 5
static Partie P[N]; static Partage G[N]; static uint32_t g = 99, T; static int perte = 12, moiEnvoi, octets, ecartsEncre, encre;
typedef struct { int de, vers, n; uint32_t a; uint8_t d[1500]; } Vol; static Vol v[4000]; static int nv;
#define JOUE(v) partageJoue(&G[k], v)
#define DE(a, b) entier(&g, a, b)
static void envoie(int vers, const void *d, int n) { octets += n; if (n > PAQUET) { puts("trame trop longue"); exit(1); }
	for (int k = 0; k < N; k++) { if (k == moiEnvoi || (vers != TOUS && vers != k + 1) || entier(&g, 0, 99) < perte || nv >= 4000) continue; Vol *q = &v[nv++]; q->de = moiEnvoi + 1; q->vers = k; q->n = n; q->a = T + entier(&g, 2, hasard(&g) < .05f ? 160 : 30); memcpy(q->d, d, n); } }
#include "table.h"
static void joueur(int k) {        // joue comme le ferait quelqu'un devant cette console, d'après ce qu'elle affiche
	Partie *p = &P[k]; Mini *m = &p->m; int h = p->moi; if (h < 0) return; float x = hasard(&g); if (p->etape == ET_TABLE) { int v = x < .05f ? tableIdee(p, h, &g) : -99; if (v == -98) { char w[TEXTE]; if (x < .01f) { tableMot(p, h, &g, w, TEXTE); partageEcrit(&G[k], w); } return; } if (v == -97) { if (x < .001f) partageEncre(&G[k], -1, encreAnnule(&p->x.de.e)); else partageEncre(&G[k], p->x.de.e.n, x < .004f ? (int)(255 | 0x13 << 8 | 0xFEFE0000u) : (int)(entier(&g, 0, 200) | entier(&g, 0, 150) << 8 | entier(&g, 0, 200) << 16 | (uint32_t)entier(&g, 0, 150) << 24)); return; } if (v != -99 && v != PASSER) partageJoue(&G[k], v); return; } if (p->etape == ET_REGLES && x < .004f) partagePret(&G[k]); if (p->etape != ET_JEU || !m->joue[h]) return; int t = m->t - m->depart;
	switch (m->id) {
		case MG_DEGAINE: if (m->phase == DEG_GO && x < .05f) partageJoue(&G[k], 0); break;
		case MG_CALCUL: if (x < .01f) partageJoue(&G[k], m->q.reponse); break;
		case MG_COULEURS: if (x < .02f) partageJoue(&G[k], m->c.encre); break;
		case MG_TAUPES: case MG_BANDITS: for (int i = 0; i < MAXTAUPES; i++) if (m->taupes[i].on && m->t < m->taupes[i].a && m->t > m->taupes[i].de + 200 && !(m->id == MG_BANDITS && m->taupes[i].doree) && !m->tapee[h][m->taupes[i].id]) partageJoue(&G[k], m->taupes[i].trou); break;
		case MG_ESCALIER: if (m->phase == ESC_CHOIX && !m->choix[h] && x < .02f) partageJoue(&G[k], entier(&g, 1, 3)); break;
		case MG_GOBELETS: if (m->phase == GOB_CHOIX && m->choix[h] < 0 && x < .05f) partageJoue(&G[k], m->reponse); break;
		case MG_CHRONO: if (m->phase == CH_COURSE && t >= m->cible) partageJoue(&G[k], 0); break;
		case MG_TREMPLIN: if (m->phase == CH_COURSE && t >= m->cible - 40) partageJoue(&G[k], 0); break;
		case MG_LIANE: if (m->phase == CH_COURSE && t >= m->cible * 1.12f) partageJoue(&G[k], 0); break;
		case MG_PHOTO: if (m->phase == CH_COURSE && t >= m->pic - 5) partageJoue(&G[k], 0); break;
		case MG_RESSORT: if (m->phase == CH_COURSE && t > 2500 && ressortHaut(m, t) > .97f) partageJoue(&G[k], 0); break;
		case MG_LABYRINTHE: { int q = m->py[h] * LAB + m->px[h]; static const int D[4] = {-LAB, 1, LAB, -1}; if (x < .1f) for (int d = 0; d < 4; d++) if (m->cases[q] >> d & 1 && m->dist[q + D[d]] < m->dist[q]) { partageJoue(&G[k], d); break; } break; }
		case MG_COUPDOEIL: case MG_VAETVIENT: if (m->phase == CO_REPOND && m->choix[h] < 0 && x < .02f) { int q = 0; for (int i = 0; i < m->nFormes; i++) q += m->formes[i].genre == m->demande; partageJoue(&G[k], m->id == MG_VAETVIENT ? m->dedans : q); } break;
#include "joueur2.h"
		case MG_CADEAUX: { Tour *u = &m->tours[h]; if (!u->fini && m->t > u->nait + 300 && abs(cadeauCentre(u->nb, m->t - u->nait) - (u->b[u->nb][0] + u->b[u->nb][1]) / 2) < 14) partageJoue(&G[k], 0); break; }
	}
}
static int place(int noeud) { for (int i = 0; i < P[0].n; i++) if (G[0].noeuds[i] == noeud) return i; return -1; }
static void faux(const char *s) { printf("FAUX : %s (t=%u)\n", s, T); exit(1); }
int main(int c, char **a) {
	printf("état : %d octets\n", (int)sizeof(Partie));
	if (c > 1) perte = atoi(a[1]);
	for (int mg = c > 2 ? atoi(a[2]) : 0; mg < NB_MG + NB_MODES - 1; mg++) { int mode = mg < NB_MG ? 0 : mg - NB_MG + 1;
		nv = 0; octets = 0; Avatar av = {1, 2, 0, 0, 0, 0, 0, 0}; char nom[20]; partieReglages(&P[0]); P[0].alea = 7 + mg; P[0].regle = REGLE_SCORE; P[0].cible = 5; memset(P[0].choisis, 0, sizeof P[0].choisis); if (mode) { P[0].mode = mode; memset(P[0].choisis, 1, sizeof P[0].choisis); } else P[0].choisis[mg] = true;
		partageHote(&G[0], &P[0], "Hôte", av, 0, envoie); for (int k = 1; k < N; k++) { snprintf(nom, 20, "Invité %d", k); partageInvite(&G[k], &P[k], k + 1, 1000 + k, nom, av, 0, envoie); }
		int i3 = 0, i5 = 0; uint32_t t0 = T, ecart = 0, manche = 0; int accord = 0, total = 0, manches = 0, compare = 0; bool parti = false, coupe = false, revenu = false; float pts[N] = {0}; Etape ve = 0;
		while (T - t0 < (mode ? 4000000 : 900000)) {
			T += 8; for (int k = 0; k < nv; k++) if (v[k].a <= T) { Vol q = v[k]; v[k--] = v[--nv]; bool dort = coupe && !revenu && (q.vers == 2 || q.de == 3); if (!dort) { moiEnvoi = q.vers; partageRecoit(&G[q.vers], q.de, q.d, q.n); } }
			if (!parti && T - t0 > 5000) { if (P[0].n != N) faux("tout le monde n'est pas au salon"); for (int k = 0; k < 2; k++) partieAjouteBot(&P[0]); i3 = place(3); i5 = place(5); parti = true; partageLance(&G[0], 5 + mg); }
			if (G[0].enPartie) partieAvance(&P[0], 8);
			for (int k = 0; k < N; k++) { moiEnvoi = k; if (coupe && !revenu && k == 2) { G[k].ms += 8; continue; } if (manches >= 2 && k == 4) { partageParti(&G[0], 5); continue; } partageMaj(&G[k], 8); if (parti && T % 16 == 0) joueur(k); }
			if (manches == 1 && !coupe && P[0].etape == ET_JEU) { coupe = true; manche = T; }        // la console 3 est mise en veille 12 s
			if (coupe && !revenu && T - manche > 12000) { if (!P[0].j[i3].bot) faux("l'absent n'est pas remplacé"); revenu = true; }
			if (P[0].etape == ET_JEU && P[0].m.t > 1000) for (int k = 1; k < 4; k++) if (!(k == 2 && coupe) && P[k].etape == ET_JEU && P[k].manche == P[0].manche) { int e = abs((int)(P[0].m.t - P[k].m.t)); if (e > (int)ecart) ecart = e; total++; accord += e < 60; }
			if (P[0].etape == ET_RESULTATS && ve != ET_RESULTATS) { manches++; compare = T + 1200; for (int i = 0; i < 4; i++) pts[i] += P[0].place[place(i + 1)] + 1; }
			if (compare && (int)T == compare) { for (int k = 1; k < 4; k++) if (!(k == 2 && coupe && !revenu)) { if (P[k].etape != P[0].etape || memcmp(P[k].place, P[0].place, sizeof P[0].place) || memcmp(P[k].m.score, P[0].m.score, sizeof P[0].m.score)) faux("résultats différents"); if (P[k].moi < 0 || G[0].noeuds[P[k].moi] != k + 1) { printf("console %d : place %d, étape %d, manche %d/%d, coupe %d revenu %d bot %d\n", k, P[k].moi, P[k].etape, P[k].manche, P[0].manche, coupe, revenu, P[0].j[P[k].moi & 7].bot); faux("mauvaise place"); } } }
			{ static int verif; if (mode && P[0].etape == ET_TABLE && T > (uint32_t)verif + 5000) { verif = T; for (int k = 1; k < 4; k++) if (!(k == 2 && coupe) && P[k].etape == ET_TABLE && P[k].tb.pas == P[0].tb.pas && mode == MO_DESSIN && P[0].tb.vedette != P[k].moi) { int n = P[k].x.de.e.n < P[0].x.de.e.n ? P[k].x.de.e.n : P[0].x.de.e.n; if (P[k].tb.vedette == P[0].tb.vedette && n && memcmp(P[k].x.de.e.p, P[0].x.de.e.p, n * 2) && P[0].t - P[0].tb.debut > 3000 && ++ecartsEncre > 40) faux("dessins différents"); encre += n; } } }
			ve = P[0].etape; if (P[0].etape == ET_PODIUM && T > (uint32_t)compare + 3000) { static uint32_t fin; if (ve != P[0].etape || !fin) fin = T; if (T - fin < 2000) continue; fin = 0; if (mode) for (int k = 1; k < 4; k++) for (int i = 0; i < P[0].n; i++) if (P[k].etape != ET_PODIUM || P[k].j[i].score != P[0].j[i].score || P[k].gagnant[i] != P[0].gagnant[i]) faux("podiums différents"); break; }
		}
		if (P[0].etape != ET_PODIUM) faux("partie jamais finie"); if (revenu && P[0].j[i3].bot) faux("le joueur revenu n'a pas repris sa place"); if (manches > 2 && !P[0].j[i5].bot) faux("le joueur parti n'est pas remplacé");
		printf("%-20s %d manches, horloges à moins de 60 ms %3d %% du temps (pire %3u), places moyennes hôte %.1f invités %.1f %.1f %.1f, %d octets/s\n", mode ? MODES[mode].nom : FICHES[mg].nom, manches, total ? accord * 100 / total : 0, ecart, pts[0] / (manches + .01f), pts[1] / (manches + .01f), pts[2] / (manches + .01f), pts[3] / (manches + .01f), (int)(octets * 1000ll / (T - t0))); fflush(stdout);
	}
	printf("Gribouillis : %d points comparés, %d écarts passagers\n", encre, ecartsEncre); puts("Sans-fil simulé : tout est bon."); return 0;
}
