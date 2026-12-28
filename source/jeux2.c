// Mini-jeux de la 0.4 : un trio début / tick / action par jeu, rangé dans JEUX2. Mêmes règles que packages/minigames de RzParty.
// Pour ajouter un jeu : son nom dans MiniId (à la fin), sa fiche dans moteur.c, son trio ici, son écran dans ecrans2.c, son décor dans scenes2.c, sa lecture en ligne dans ligne2.c.
#include "moteur.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define ALEA (&P->alea)
#define TOUS2(i) for (int i = 0; i < MAXJ; i++) if (m->joue[i])
bool ensemble(int id) { return id == MG_ESCALIER || id == MG_BOMBE || id == MG_TRESOR; }
static void melangeU(uint32_t *g, uint8_t *l, int n) { for (int i = n - 1; i > 0; i--) { int k = entier(g, 0, i); uint8_t t = l[i]; l[i] = l[k]; l[k] = t; } }
static void prevoit(Partie *P, int i, float dans, int v) { Mini *m = &P->m; m->botA[i] = m->t + (uint32_t)(dans < 60 ? 60 : dans); m->botV[i] = v; m->botPret[i] = true; }      // le bot jouera v plus tard
static void botsJouent(Partie *P) { Mini *m = &P->m; TOUS2(i) if (P->j[i].bot && m->botPret[i] && m->t >= m->botA[i]) { m->botPret[i] = false; JEUX2[m->id].joue(P, i, m->botV[i]); } }
static void eclair(Mini *m, int i, int v) { m->flash[i] = v; m->flashA[i] = m->t; }
static void points(Mini *m, int i, int n) { m->score[i] += n; m->pts[i] = m->score[i]; }
static bool partage(const Partie *P) { return P->nHum > 1 && !P->reseau; }
// 3, 2 puis 1 point dans l'ordre d'arrivée ; en se passant la console, l'ordre n'a pas de sens : c'est la rapidité qui compte
static int prime(Partie *P, uint32_t duree) { Mini *m = &P->m; int n = m->nBon++; if (partage(P)) { uint32_t t = m->t - m->depart; n = t < duree * .34f ? 0 : t < duree * .67f ? 1 : 2; } return n == 0 ? 3 : n == 1 ? 2 : 1; }
static void phase(Mini *m, int ph, uint32_t dure) { m->phase = ph; m->depart = m->t; m->finPhase = m->t + dure; }
static void nouveauTour(Mini *m) { m->tour++; m->nBon = 0; TOUS2(i) { m->choix[i] = -1; m->verdict[i] = 0; m->nMien[i] = 0; m->botPret[i] = false; } }
static void siTous(Mini *m, bool fini, uint32_t dans) { if (fini && m->finPhase > m->t + dans) m->finPhase = m->t + dans; }
static bool tousChoisi(const Mini *m) { TOUS2(i) if (m->choix[i] < 0) return false; return true; }
static bool tousJuges(const Mini *m) { TOUS2(i) if (!m->verdict[i]) return false; return true; }
static float botVite(Partie *P, int i, float moy, float ec, float chaos, float mini) { Talent s = talent(P, i); return fmaxf(mini, gauss(ALEA, moy / s.vitesse, ec + s.chaos * chaos)); }
static bool adroit(Partie *P, int i, float k) { return hasard(ALEA) < talent(P, i).adresse * k; }

// ───────────── Aiguillages ─────────────
const char *STATIONS[8] = {"la Maison", "le Château", "la Forêt", "la Plage", "la Montagne", "l'Usine", "la Fête foraine", "la Ferme"};
static void trainPret(Partie *P) { Mini *m = &P->m; nouveauTour(m); phase(m, J_AVANT, 1800); int f; do { for (int i = 0; i < 8; i++) m->suite[i] = i; melangeU(ALEA, m->suite, 8); f = 0; for (int i = 0; i < 8; i++) f += m->suite[i] == i; } while (f > 2); m->reponse = entier(ALEA, 0, 7); }
static void trainDebut(Partie *P) { trainPret(P); }
static void trainJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->phase != J_JEU || m->choix[i] >= 0 || v < 0 || v > 7) return; m->choix[i] = v; m->tms[i] = m->t - m->depart; siTous(m, tousChoisi(m), 400); }
static void trainTick(Partie *P) {
	Mini *m = &P->m; botsJouent(P); if (m->t < m->finPhase) return;
	if (m->phase == J_AVANT) { phase(m, J_JEU, 14000); int s = 0; while (m->suite[s] != m->reponse) s++;
		TOUS2(i) if (P->j[i].bot) { int v = s; if (!adroit(P, i, .92f)) { v += hasard(ALEA) < .5f ? -1 : 1; v = v < 0 ? 0 : v > 7 ? 7 : v; } prevoit(P, i, botVite(P, i, 4200, 900, 2500, 900), v); } }
	else if (m->phase == J_JEU) { int pre = -1; TOUS2(i) if (m->choix[i] >= 0 && m->suite[m->choix[i]] == m->reponse && (pre < 0 || m->tms[i] < m->tms[pre])) pre = i;
		TOUS2(i) { bool ok = m->choix[i] >= 0 && m->suite[m->choix[i]] == m->reponse; m->verdict[i] = ok ? 1 : -1; if (ok) { bool vite = partage(P) ? m->tms[i] < 4500 : i == pre; points(m, i, vite ? 2 : 1); m->rec[i]++; } m->dep[i] += m->choix[i] < 0 ? 14000 : m->tms[i]; eclair(m, i, ok ? 1 : -1); } phase(m, J_APRES, 3200); }
	else if (m->tour < 6) trainPret(P); else m->fini = true;
}

// ───────────── Courses calculées pas à pas : Haies et Alunissage ─────────────
static void coursePas(Mini *m, Course *c) {               // un pas de 20 ms, toujours le même calcul sur toutes les consoles et sur le serveur
	uint32_t t = c->pas * PAS_MS; const float dt = PAS_MS / 1000.f;
	if (m->id == MG_HAIES) {
		while (c->lu < c->nAct && c->act[c->lu] <= t) { if (t >= c->airFin) c->airFin = c->act[c->lu] + 440; c->lu++; }
		c->v = fminf(8, c->v + 5 * dt); float av = c->x; c->x += c->v * dt; bool air = t < c->airFin;
		for (int k = 0; k < m->nHaies; k++) if (av < m->haies[k] && c->x >= m->haies[k] && !air && !(c->rate >> k & 1)) { c->rate |= 1 << k; c->v = 1.2f; }
		if (c->x >= COURSE) { c->x = COURSE; c->fini = t + PAS_MS; }
	} else {
		while (c->lu < c->nAct && c->act[c->lu] <= t) { c->marche = !c->marche; c->lu++; }
		bool on = c->marche && c->e > 0; if (on) c->e = fmaxf(0, c->e - dt); c->v += (1.62f - (on ? 3.4f : 0)) * dt; c->x -= c->v * dt; if (c->x <= 0) { c->x = 0; c->fini = t + PAS_MS; }
	}
	c->pas++;
}
static void courseZero(const Mini *m, Course *c) { uint8_t n = c->nAct; uint16_t a[MAXACT]; memcpy(a, c->act, sizeof a); memset(c, 0, sizeof *c); c->nAct = n; memcpy(c->act, a, sizeof a); if (m->id == MG_ALUNISSAGE) { c->x = TOTAL_LUNE; c->v = 2; c->e = 16; } }
static void courseVa(Mini *m, Course *c) { uint32_t t = m->t - m->depart, max = 32000; if (t > max) t = max; while (!c->fini && c->pas * PAS_MS < (int)t) coursePas(m, c); }
static void courseAct(Mini *m, Course *c) { int a = (m->t - m->depart) / PAS_MS * PAS_MS; if (c->nAct >= MAXACT) return; if (c->nAct && a <= c->act[c->nAct - 1]) a = c->act[c->nAct - 1] + PAS_MS; c->act[c->nAct++] = a; if (a < c->pas * PAS_MS) courseZero(m, c); courseVa(m, c); }      // action arrivée en retard : on rejoue la course depuis le début
// En ligne, on ne fait que rejouer les actions reçues
void courseRecoit(Mini *m, int i, const uint16_t *a, int n) { Course *c = &m->cou[i]; if (n && n == c->nAct) return; bool tard = !n || n < c->nAct; for (int k = c->nAct; k < n; k++) tard |= a[k] < c->pas * PAS_MS; if (n) memcpy(c->act, a, n * sizeof *a); c->nAct = n; if (tard) courseZero(m, c); }
void courseSuit(Mini *m, int i) { courseVa(m, &m->cou[i]); }
void courseAjoute(Mini *m, int i) { courseAct(m, &m->cou[i]); }
static int noteLune(const Course *c) { if (!c->fini || c->v > VITE) return 0; return (int)lroundf(50 + (VITE - fmaxf(0, c->v)) / VITE * 40 + c->e / 16 * 10); }
static void lunePret(Partie *P) { Mini *m = &P->m; nouveauTour(m); phase(m, J_AVANT, 2500); TOUS2(i) { m->cou[i].nAct = 0; courseZero(m, &m->cou[i]); } }
static void luneDebut(Partie *P) { lunePret(P); }
static void luneJoue(Partie *P, int i, int v) { Mini *m = &P->m; Course *c = &m->cou[i]; if (m->phase != J_JEU || m->verdict[i] || (c->nAct & 1) == (v != 0)) return; courseAct(m, c); }
static void luneTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == J_JEU) { bool tous = true; uint32_t e = m->t - m->depart, g = P->reseau ? 800 : 0;
		TOUS2(i) { Course *c = &m->cou[i]; courseVa(m, c); if (P->j[i].bot && !c->fini && m->t >= m->botA[i]) { m->botA[i] = m->t + 100; Talent s = talent(P, i); float *f = &m->haies[i]; if (!m->botPret[i]) { m->botPret[i] = true; *f = .21f + (1 - s.adresse) * .12f + gauss(ALEA, 0, .01f + (1 - s.adresse) * .1f + s.chaos * .03f); if (*f < .15f) *f = .15f;        // plus lent, le carburant ne suffit pas
				 m->botV[i] = (int)(100 * (.6f + (1 - s.adresse) * 4 + hasard(ALEA) * s.chaos * 3)); } luneJoue(P, i, c->v > m->botV[i] / 100.f + c->x * *f); }
			if (!m->verdict[i] && ((c->fini && e >= c->fini + g) || e >= D_LUNE + g)) { int n = noteLune(c); m->verdict[i] = n ? 1 : -1; m->essai[i] = n; if (n > m->score[i]) { m->score[i] = m->rec[i] = n; m->pts[i] = n; } eclair(m, i, n ? 1 : -1); } tous &= m->verdict[i] != 0; }
		if (tous) phase(m, J_APRES, 3200); return; }
	if (m->t < m->finPhase) return;
	if (m->phase == J_AVANT) { phase(m, J_JEU, D_LUNE); TOUS2(i) { m->botA[i] = m->t; m->botPret[i] = false; } } else if (m->tour < 2) lunePret(P); else m->fini = true;
}
static void haiesDebut(Partie *P) { Mini *m = &P->m; nouveauTour(m); phase(m, J_AVANT, 2500); float x = 12; m->nHaies = 0; for (int i = 0; i < 11; i++) { if (x < COURSE - 4) m->haies[m->nHaies++] = roundf(x * 10) / 10; x += 7 + hasard(ALEA) * 4.5f; } TOUS2(i) { m->cou[i].nAct = 0; courseZero(m, &m->cou[i]); } }
static void haiesJoue(Partie *P, int i, int v) { Mini *m = &P->m; (void)v; if (m->phase == J_JEU && !m->verdict[i] && m->t >= m->depart + m->cou[i].airFin) courseAct(m, &m->cou[i]); }
static void haiesTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == J_JEU) { bool tous = true; uint32_t e = m->t - m->depart, g = P->reseau ? 800 : 0;
		TOUS2(i) { Course *c = &m->cou[i]; courseVa(m, c);
			if (P->j[i].bot && !c->fini) { int k = 0; while (k < m->nHaies && m->haies[k] <= c->x) k++; if (k < m->nHaies) { if (m->botV[i] != k + 1) { m->botV[i] = k + 1; Talent s = talent(P, i); m->tms[i] = (int)gauss(ALEA, 220, 30 + (1 - s.adresse) * 500 + s.chaos * 120); } if ((m->haies[k] - c->x) / fmaxf(1, c->v) * 1000 <= m->tms[i]) { haiesJoue(P, i, 0); m->tms[i] = -9999; } } }
			if (!m->verdict[i] && ((c->fini && e >= c->fini + g) || e >= D_HAIES + g)) { m->verdict[i] = c->fini ? 1 : -1; m->score[i] = m->rec[i] = c->fini; m->pts[i] = c->fini ? 1e6 - c->fini : 1; m->dep[i] = c->fini ? 0 : 1000 - c->x; eclair(m, i, c->fini ? 1 : -1); } tous &= m->verdict[i] != 0; }
		if (tous) phase(m, J_APRES, 2500); return; }
	if (m->t < m->finPhase) return;
	if (m->phase == J_AVANT) phase(m, J_JEU, D_HAIES); else m->fini = true;
}

// ───────────── Coupe juste ─────────────
const Part PARTS[11] = {{"la moitié", .5f}, {"un tiers", 1 / 3.f}, {"les deux tiers", 2 / 3.f}, {"un quart", .25f}, {"les trois quarts", .75f}, {"un cinquième", .2f}, {"les quatre cinquièmes", .8f}, {"10 %", .1f}, {"40 %", .4f}, {"60 %", .6f}, {"85 %", .85f}};
static void coupeTour(Partie *P) { Mini *m = &P->m; nouveauTour(m); phase(m, J_JEU, 12000); m->demande = m->paquet[m->tour - 1]; m->large = 700 + entier(ALEA, 0, 300); m->incline = entier(ALEA, -100, 100); m->depart0 = 150 + entier(ALEA, 0, 700);
	TOUS2(i) if (P->j[i].bot) { Talent s = talent(P, i); int v = (int)(1000 * gauss(ALEA, PARTS[m->demande].v, .015f + (1 - s.adresse) * .2f + s.chaos * .04f)); prevoit(P, i, 1800 + hasard(ALEA) * 4500 / s.vitesse, v < 0 ? 0 : v > 1000 ? 1000 : v); } }
static void coupeDebut(Partie *P) { Mini *m = &P->m; for (int i = 0; i < 11; i++) m->paquet[i] = i; melangeU(ALEA, m->paquet, 11); coupeTour(P); }
static void coupeJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->phase != J_JEU || m->choix[i] >= 0 || v < 0 || v > 1000) return; m->choix[i] = v; siTous(m, tousChoisi(m), 500); }
static void coupeTick(Partie *P) {
	Mini *m = &P->m; botsJouent(P); if (m->t < m->finPhase) return;
	if (m->phase == J_JEU) { TOUS2(i) { int g = 0; if (m->choix[i] >= 0) { float e = fabsf(m->choix[i] / 1000.f - PARTS[m->demande].v) * 100; g = 20 - (int)lroundf(e); if (g < 0) g = 0; m->tms[i] += (int)(1000 - e * 10); m->nMien[i] = 1; } m->essai[i] = g; points(m, i, g); m->verdict[i] = g >= 10 ? 1 : -1; eclair(m, i, m->verdict[i]); } phase(m, J_APRES, 4200); }
	else if (m->tour < 5) coupeTour(P); else { TOUS2(i) m->rec[i] = m->tms[i] / 50; m->fini = true; }
}

// ───────────── Ballons volants ─────────────
#define MONTEE 4200
static void ballonsDebut(Partie *P) { Mini *m = &P->m; m->fin = D_BALLONS; m->demande = entier(ALEA, 0, 3); m->ancienne = -2; m->change = 6000; m->prochaine = 500; memset(m->bal, 0, sizeof m->bal); }
static void ballonsJoue(Partie *P, int i, int id) {
	Mini *m = &P->m; Ballon *b = NULL; for (int k = 0; k < MAXBAL; k++) if (m->bal[k].on && m->bal[k].id == id) b = &m->bal[k];
	if (!b || m->t < b->de || m->t > b->de + MONTEE + 300 || id >= TAUPES_ID || m->tapee[i][id]) return;
	m->tapee[i][id] = 1; bool ok = b->coul < 0 || b->coul == m->demande || (b->coul == m->ancienne && m->t < m->change - 1 && m->t < (uint32_t)m->depart0);
	if (ok) { m->score[i] += b->coul < 0 ? 3 : 1; m->rec[i]++; m->dep[i]--; } else if (m->score[i]) m->score[i]--;
	m->pts[i] = m->score[i]; eclair(m, i, ok ? b->coul < 0 ? 2 : 1 : -1);
}
static void ballonsTick(Partie *P) {
	Mini *m = &P->m; for (int k = 0; k < MAXBAL; k++) if (m->bal[k].on && m->t > m->bal[k].de + MONTEE + 300) m->bal[k].on = false;
	if (m->t >= m->change) { m->ancienne = m->demande; m->depart0 = m->t + 300; m->demande = (m->demande + entier(ALEA, 1, 3)) % 4; m->change = m->t + (uint32_t)(6000 * (.7f + hasard(ALEA) * .6f)); }
	if (m->t >= m->prochaine && m->t < m->fin) { int k = 0; while (k < MAXBAL && m->bal[k].on) k++;
		if (k < MAXBAL && m->taupeId < TAUPES_ID) { float r = hasard(ALEA); m->bal[k] = (Ballon){true, m->taupeId++, 6 + entier(ALEA, 0, 88), r < .05f ? -1 : r < .38f ? m->demande : entier(ALEA, 0, 3), m->t}; Ballon *b = &m->bal[k];
			TOUS2(i) if (P->j[i].bot) { bool veut = b->coul < 0 || b->coul == m->demande; Talent s = talent(P, i); if (!m->botPret[i] && (veut ? hasard(ALEA) <= s.adresse * .85f : hasard(ALEA) <= (1 - s.adresse) * .6f + s.chaos * .08f)) prevoit(P, i, fminf(3800, botVite(P, i, 900, 200, 500, 250)), b->id); } }
		m->prochaine = m->t + (uint32_t)(fmaxf(260, 640 - m->t / 60.f) * (.7f + hasard(ALEA) * .6f)); }
	botsJouent(P); if (m->t >= m->fin) m->fini = true;
}

// ───────────── Patate explosive ─────────────
static const char MOTS[30][8] = {"BOUM", "FEU", "TIC", "TAC", "PAF", "ZUT", "VITE", "COURS", "HOP", "OUPS", "CHAUD", "MECHE", "PATATE", "SAUTE", "FILE", "PASSE", "VOLE", "OUF", "BRAVO", "TOP", "LAPIN", "PIZZA", "ROBOT", "NUAGE", "SUPER", "JOUE", "ZOOM", "BOND", "FUSEE", "RIRE"};
// rec : ordre d'élimination, 0 tant qu'on est en lice
static int autreQue(Partie *P, int i) { Mini *m = &P->m; int l[MAXJ], n = 0; TOUS2(k) if (k != i && !m->rec[k]) l[n++] = k; return n ? l[entier(ALEA, 0, n - 1)] : -1; }
static void bombeVers(Partie *P, int i) {
	Mini *m = &P->m; m->porteur = i; m->tour++; m->nSuite = 0; int k; do k = entier(ALEA, 0, 29); while (!strcmp(MOTS[k], m->mot)); strcpy(m->mot, MOTS[k]);
	int n = 0; for (char *c = m->mot; *c; c++) if (!memchr(m->lettres, *c, n)) m->lettres[n++] = *c;
	while (n < 8) { char c = "ABCDEFGHIJLMNOPRSTUVZ"[entier(ALEA, 0, 20)]; if (!memchr(m->lettres, c, n)) m->lettres[n++] = c; } melangeU(ALEA, (uint8_t *)m->lettres, 8);
	m->versQui = autreQue(P, i); m->aQui = P->j[i].bot || P->reseau ? -1 : i; if (P->j[i].bot) prevoit(P, i, botVite(P, i, 900, 200, 600, 350), 0);
}
static void bombeDebut(Partie *P) { Mini *m = &P->m; m->porteur = m->versQui = m->victime = m->aQui = -1; phase(m, J_AVANT, 1200); }
static void bombeJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; if (m->phase != J_JEU || i != m->porteur || v < 0 || v > 7) return;
	if (m->lettres[v] == m->mot[m->nSuite]) { m->nSuite++; if (!m->mot[m->nSuite]) { if (P->reseau == INVITE) { m->porteur = -1; return; } if (m->versQui >= 0) bombeVers(P, m->versQui); } } else { m->nSuite = 0; eclair(m, i, -1); }
}
static void bombeTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == J_JEU) { int i = m->porteur; uint32_t r = reste(m->boum, m->t); m->chaleur = r < m->meche * .25f ? 2 : r < m->meche * .55f ? 1 : 0;
		if (i >= 0 && P->j[i].bot && m->t >= m->botA[i]) { Talent s = talent(P, i); m->botA[i] = m->t + (uint32_t)botVite(P, i, 520, 90, 350, 140); char *c = memchr(m->lettres, m->mot[m->nSuite], 8); bombeJoue(P, i, hasard(ALEA) < .6f + s.adresse * .38f && c ? c - m->lettres : entier(ALEA, 0, 7)); }
		if (m->t >= m->boum) { i = m->porteur; int n = 0, r2 = 0; TOUS2(k) { n += !m->rec[k]; r2 += m->rec[k] > 0; } m->rec[i] = r2 + 1; m->pts[i] = r2 + 1; m->victime = i; m->porteur = m->aQui = -1; eclair(m, i, -1); TOUS2(k) if (!m->rec[k]) m->pts[k] = 100; m->variante = n - 1; phase(m, J_APRES, 2500); }
		return; }
	if (m->t < m->finPhase) return;
	if (m->phase == J_APRES && m->variante <= 1) { TOUS2(k) m->score[k] = !m->rec[k]; m->fini = true; return; }
	m->victime = -1; phase(m, J_JEU, 0); m->meche = 9000 + entier(ALEA, 0, 8000); m->boum = m->t + m->meche; bombeVers(P, autreQue(P, -1));
}

// ───────────── Course d'escargots ─────────────
static void escargotsDebut(Partie *P) { Mini *m = &P->m; nouveauTour(m); phase(m, J_AVANT, 2500); }
static void escargotsJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; Course *c = &m->cou[i]; (void)v; if (m->phase != J_JEU || m->verdict[i] || m->t < m->bloque[i]) return; int t = m->t - m->depart, k = 0;
	for (int q = 0; q < c->nAct; q++) if (c->act[q] + 1000 > t) c->act[k++] = c->act[q]; 
	c->nAct = k; c->act[c->nAct++] = t; if (c->nAct > 8) { m->bloque[i] = m->t + 1300; c->nAct = 0; eclair(m, i, -1); return; }
	m->score[i]++; if (m->score[i] >= ESCARGOT) { m->verdict[i] = 1; m->rec[i] = t; eclair(m, i, 1); }
	m->pts[i] = m->rec[i] ? 1e6 - m->rec[i] : m->score[i];
}
static void escargotsTick(Partie *P) {
	Mini *m = &P->m; if (m->phase == J_JEU) { TOUS2(i) if (P->j[i].bot && m->t >= m->botA[i]) { Talent s = talent(P, i); int rec = 0; for (int q = 0; q < m->cou[i].nAct; q++) rec += m->cou[i].act[q] + 1000 > (int)(m->t - m->depart); if (rec < 7 || hasard(ALEA) > .55f + s.adresse * .45f) escargotsJoue(P, i, 1);        // un bon joueur se retient avant d'être essoufflé
			 m->botA[i] = m->t + (uint32_t)fmaxf(70, gauss(ALEA, 1000 / fminf(9.5f, 5 + s.vitesse * 1.6f + s.chaos * 1.5f), 25 + s.chaos * 60)); } if (tousJuges(m) || m->t >= m->finPhase) phase(m, J_APRES, 2500); return; }
	if (m->t < m->finPhase) return;
	if (m->phase == J_AVANT) { phase(m, J_JEU, D_ESCARGOTS); TOUS2(i) m->botA[i] = m->t + 200 + entier(ALEA, 0, 300); } else m->fini = true;
}

// ───────────── Cornet glacé ─────────────
const char *PARFUMS[6] = {"Fraise", "Chocolat", "Vanille", "Pistache", "Myrtille", "Citron"};
static void glacesTour(Partie *P) { Mini *m = &P->m; nouveauTour(m); m->nSuite = 2 + m->tour; phase(m, J_AVANT, 1200 + m->nSuite * 600); for (int i = 0; i < m->nSuite; i++) do m->suite[i] = entier(ALEA, 0, 5); while (i && m->suite[i] == m->suite[i - 1]); }
static void glacesDebut(Partie *P) { glacesTour(P); }
static void glacesJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; if (m->phase != J_JEU || m->verdict[i] || v > 5) return; if (v < 0) { if (m->nMien[i]) m->nMien[i]--; return; }
	m->mien[i][m->nMien[i]++] = v; if (m->nMien[i] < m->nSuite) return;
	bool ok = !memcmp(m->mien[i], m->suite, m->nSuite); m->verdict[i] = ok ? 1 : -1; if (ok) points(m, i, prime(P, 10000)); eclair(m, i, m->verdict[i]); siTous(m, tousJuges(m), 400);
}
static void glacesTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == J_JEU) TOUS2(i) if (P->j[i].bot && !m->verdict[i] && m->t >= m->botA[i]) { int k = m->nMien[i], v = m->suite[k]; if (k == m->botV[i]) v = (v + 1) % 6; m->botA[i] = m->t + 90; glacesJoue(P, i, v); }
	if (m->t < m->finPhase) return;
	if (m->phase == J_AVANT) { phase(m, J_JEU, 10000); TOUS2(i) if (P->j[i].bot) { m->botV[i] = adroit(P, i, 1) && hasard(ALEA) > (m->nSuite - 3) * .08f ? -1 : entier(ALEA, 0, m->nSuite - 1); m->botA[i] = m->t + (uint32_t)fminf(9000, botVite(P, i, 1500 + m->nSuite * 650, 500, 1200, 1200)); } }
	else if (m->phase == J_JEU) phase(m, J_APRES, 2600); else if (m->tour < 4) glacesTour(P); else m->fini = true;
}

// ───────────── Mémo-flash ─────────────
static const uint8_t MEMN[4] = {6, 6, 4, 9};              // touches possibles : couleurs, formes, propositions, chiffres
static void memoTour(Partie *P) {
	Mini *m = &P->m; m->tour++; m->variante = (m->tour - 1) % 4; m->nSuite = 3 + (m->tour - 1) / 2 + (m->variante == MEM_DISPARU); TOUS2(i) { m->nMien[i] = 0; if (m->verdict[i] >= 0) m->verdict[i] = 0; m->botPret[i] = false; }
	phase(m, J_AVANT, 1800 + 600 * m->nSuite); uint8_t l[36]; for (int i = 0; i < 36; i++) l[i] = i; melangeU(ALEA, l, 36);
	if (m->variante == MEM_DISPARU) { memcpy(m->suite, l, m->nSuite); m->trou = entier(ALEA, 0, m->nSuite - 1); m->props[0] = l[m->trou]; for (int k = 1; k < 4; k++) m->props[k] = l[m->nSuite + k]; melangeU(ALEA, m->props, 4); m->reponse = 0; while (m->props[m->reponse] != m->suite[m->trou]) m->reponse++; }
	else for (int i = 0; i < m->nSuite; i++) m->suite[i] = entier(ALEA, 0, MEMN[m->variante] - 1);
}
static void memoDebut(Partie *P) { memoTour(P); }
static int memoLong(const Mini *m) { return m->variante == MEM_DISPARU ? 1 : m->nSuite; }
static void memoJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; if (m->phase != J_JEU || m->verdict[i] < 0 || m->nMien[i] >= memoLong(m) || v >= MEMN[m->variante]) return; if (v < 0) { if (m->nMien[i]) m->nMien[i]--; return; }
	m->mien[i][m->nMien[i]++] = v; if (m->nMien[i] < memoLong(m)) return; m->tms[i] = m->t; bool tous = true; TOUS2(k) tous &= m->verdict[k] < 0 || m->nMien[k] >= memoLong(m); siTous(m, tous, 400);
}
static void memoTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == J_JEU) TOUS2(i) if (P->j[i].bot && m->verdict[i] >= 0 && m->nMien[i] < memoLong(m) && m->t >= m->botA[i]) { int k = m->nMien[i], v = m->variante == MEM_DISPARU ? m->reponse : m->suite[k]; if (k == m->botV[i]) v = (v + 1 + entier(ALEA, 0, MEMN[m->variante] - 2)) % MEMN[m->variante]; m->botA[i] = m->t + 90; memoJoue(P, i, v); }
	if (m->t < m->finPhase) return;
	if (m->phase == J_AVANT) { phase(m, J_JEU, 7000 + 900 * m->nSuite); TOUS2(i) if (P->j[i].bot) { Talent s = talent(P, i); bool sait = m->nSuite <= 2.5f + 6 * s.adresse + gauss(ALEA, 0, .8f + s.chaos * 2); m->botV[i] = sait ? -1 : entier(ALEA, 0, memoLong(m) - 1); m->botA[i] = m->t + (uint32_t)fmaxf(900, (1200 + m->nSuite * 420) / s.vitesse + gauss(ALEA, 0, 300)); } }
	else if (m->phase == J_JEU) { int n = 0; TOUS2(i) if (m->verdict[i] >= 0) { int k = 0, l = memoLong(m); while (k < m->nMien[i] && m->mien[i][k] == (m->variante == MEM_DISPARU ? m->reponse : m->suite[k])) k++; bool ok = k >= l; m->verdict[i] = ok ? 1 : -1; m->pts[i] = m->tour * 100 + (ok ? 50 : k); m->dep[i] = ok ? 0 : m->nMien[i] >= l ? m->tms[i] : m->t; m->score[i] = m->rec[i] = ok ? m->tour : m->tour - 1; n += ok; eclair(m, i, ok ? 1 : -1); }
		m->nBon = n; phase(m, J_APRES, 2800); }
	else { int nj = 0; TOUS2(i) nj++; if (m->nBon <= (nj > 1 ? 1 : 0) || m->tour >= 10) m->fini = true; else memoTour(P); }
}

// ───────────── Drôle de mouton ─────────────
static const uint8_t TROUPEAU[7][2] = {{3, 3}, {4, 3}, {4, 4}, {5, 4}, {5, 5}, {5, 5}, {6, 5}};          // couché : l'écran du bas est plus large que haut
static void moutonTour(Partie *P) { Mini *m = &P->m; nouveauTour(m); m->cols = TROUPEAU[m->tour - 1][0]; m->rangs = TROUPEAU[m->tour - 1][1]; int c = m->cols * m->rangs; m->variante = m->paquet[m->tour - 1]; m->reponse = entier(ALEA, 0, c - 1); phase(m, J_JEU, 14000); TOUS2(i) { m->bloque[i] = 0; if (P->j[i].bot) { float a = botVite(P, i, 1100 + c * 150, 500 + c * 35, 1200, 900); bool ok = adroit(P, i, 1); prevoit(P, i, ok ? a : a * .7f, ok ? m->reponse : (m->reponse + entier(ALEA, 1, c - 1)) % c); } } }
static void moutonDebut(Partie *P) { Mini *m = &P->m; for (int i = 0; i < 8; i++) m->paquet[i] = i; melangeU(ALEA, m->paquet, 8); moutonTour(P); }
static void moutonJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; if (m->phase != J_JEU || m->verdict[i] || m->t < m->bloque[i] || v < 0 || v >= m->cols * m->rangs) return;
	if (v == m->reponse) { points(m, i, prime(P, 9000)); m->verdict[i] = 1; m->dep[i] += m->t - m->depart; eclair(m, i, 1); siTous(m, tousJuges(m), 400); } else { m->bloque[i] = m->t + 1500; eclair(m, i, -1); if (P->j[i].bot) prevoit(P, i, 2200, m->reponse); }
}
static void moutonTick(Partie *P) { Mini *m = &P->m; botsJouent(P); if (m->t < m->finPhase) return; if (m->phase == J_JEU) { TOUS2(i) if (!m->verdict[i]) { m->dep[i] += 14000; m->verdict[i] = -1; } phase(m, J_APRES, 2200); } else if (m->tour < 7) moutonTour(P); else m->fini = true; }

// ───────────── Ombres chinoises ─────────────
static void ombresTour(Partie *P) {
	Mini *m = &P->m; nouveauTour(m); int c = m->paquet[m->tour - 1]; m->demande = c; m->props[0] = c; for (int k = 1; k < 4; k++) { int x; bool vu; do { x = entier(ALEA, 0, SUPPORT - 1); vu = false; for (int q = 0; q < k; q++) vu |= m->props[q] == x; } while (vu); m->props[k] = x; }
	melangeU(ALEA, m->props, 4); m->reponse = 0; while (m->props[m->reponse] != c) m->reponse++; float a = fminf(70, m->tour * 12); m->incline = (int)((hasard(ALEA) - .5f) * a); m->miroir = m->tour > 3 && hasard(ALEA) < .5f; phase(m, J_JEU, 7000);
	float dur = abs(m->incline) / 70.f + (m->miroir ? .3f : 0); TOUS2(i) if (P->j[i].bot) { bool ok = hasard(ALEA) < talent(P, i).adresse - dur * .25f; prevoit(P, i, fminf(6500, botVite(P, i, 2200 + dur * 1500, 500, 900, 700)), ok ? m->reponse : (m->reponse + entier(ALEA, 1, 3)) % 4); }
}
static void ombresDebut(Partie *P) { Mini *m = &P->m; for (int i = 0; i < SUPPORT; i++) m->paquet[i] = i; melangeU(ALEA, m->paquet, SUPPORT); ombresTour(P); }
static void ombresJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->phase != J_JEU || m->verdict[i] || v < 0 || v > 3) return; m->choix[i] = v; bool ok = v == m->reponse; m->verdict[i] = ok ? 1 : -1; if (ok) points(m, i, prime(P, 7000) == 3 ? 3 : 1); m->dep[i] += ok ? m->t - m->depart : 7000; eclair(m, i, m->verdict[i]); siTous(m, tousJuges(m), 400); }
static void ombresTick(Partie *P) { Mini *m = &P->m; botsJouent(P); if (m->t < m->finPhase) return; if (m->phase == J_JEU) { TOUS2(i) if (!m->verdict[i]) { m->dep[i] += 7000; m->verdict[i] = -1; } phase(m, J_APRES, 2000); } else if (m->tour < 7) ombresTour(P); else m->fini = true; }

// ───────────── Paires de fruits ─────────────
// mien[i][0..1] : cartes ouvertes ; nMien : combien ; index[i] : cartes trouvées (bits) ; hauteur[i] : cartes déjà vues par un bot (bits)
static void pairesDebut(Partie *P) { Mini *m = &P->m; m->fin = D_PAIRES; uint8_t f[10]; for (int i = 0; i < 10; i++) f[i] = i; melangeU(ALEA, f, 10); for (int i = 0; i < 16; i++) m->suite[i] = f[i / 2]; melangeU(ALEA, m->suite, 16); TOUS2(i) { m->index[i] = m->hauteur[i] = 0; m->nMien[i] = 0; m->essai[i] = 0; m->botA[i] = 700 + entier(ALEA, 0, 500); } }
static void pairesJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; if (m->nMien[i] == 2 && m->t >= m->bloque[i]) m->nMien[i] = 0;
	if (v < 0 || v > 15 || m->t < m->bloque[i] || (m->index[i] >> v & 1) || m->nMien[i] >= 2 || (m->nMien[i] == 1 && m->mien[i][0] == v) || m->t >= m->fin) return;
	m->mien[i][m->nMien[i]++] = v; m->hauteur[i] |= 1 << v; if (m->nMien[i] < 2) return; m->essai[i]++; int a = m->mien[i][0];
	if (m->suite[a] == m->suite[v]) { m->index[i] |= 1 << a | 1 << v; m->nMien[i] = 0; m->score[i]++; bool fin = m->score[i] == 8; if (fin) { m->rec[i] = m->essai[i]; m->verdict[i] = 1; } m->pts[i] = fin ? 1e6 - m->t : m->score[i]; m->dep[i] = m->t; eclair(m, i, 1); } else { m->bloque[i] = m->t + 800; eclair(m, i, -1); }
}
static void pairesTick(Partie *P) {
	Mini *m = &P->m; TOUS2(i) { if (m->nMien[i] == 2 && m->t >= m->bloque[i]) m->nMien[i] = 0;
		if (P->j[i].bot && !m->verdict[i] && m->t >= m->botA[i] && m->t >= m->bloque[i]) { bool bon = adroit(P, i, .95f); int v = -1; uint32_t vu = m->hauteur[i] & ~m->index[i];
			if (m->nMien[i] == 1) { int a = m->mien[i][0]; for (int k = 0; k < 16; k++) if (k != a && m->suite[k] == m->suite[a] && vu >> k & 1 && bon) v = k; }
			else if (bon) for (int a = 0; a < 16; a++) for (int k = 0; k < a; k++) if (m->suite[a] == m->suite[k] && vu >> a & 1 && vu >> k & 1) v = a;
			for (int e = 0; v < 0 && e < 200; e++) { int k = entier(ALEA, 0, 15); if (!(m->index[i] >> k & 1) && !(m->nMien[i] == 1 && m->mien[i][0] == k) && (e > 60 || !(vu >> k & 1))) v = k; }
			pairesJoue(P, i, v); m->botA[i] = m->t + (uint32_t)botVite(P, i, 850, 150, 500, 350); } }
	if (tousJuges(m) && m->fin > m->t + 800) m->fin = m->t + 800;
	if (m->t >= m->fin) m->fini = true;
}

// ───────────── Tirs au but ─────────────
float jauge(int t) { float p = (t % 1400) / 1400.f; return p < .5f ? p * 2 : 2 - p * 2; }
static int tir(float p, int d, int g) { if (p > .92f) return DESSUS; if (p >= .72f && p <= .8f) return BUT; if (d == g) return ARRET; if (p < .55f && abs(d - g) == 1) return ARRET; return BUT; }
static void penaltyTour(Partie *P) { Mini *m = &P->m; nouveauTour(m); phase(m, J_JEU, 6000); TOUS2(i) if (P->j[i].bot) { Talent s = talent(P, i); prevoit(P, i, fmaxf(80, gauss(ALEA, entier(ALEA, 0, 1) * 1400 + 532, (1 - s.adresse) * 900 + s.chaos * 160 + 25)), entier(ALEA, 0, 2)); } }
static void penaltyDebut(Partie *P) { penaltyTour(P); }
static void penaltyJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->phase != J_JEU || m->choix[i] >= 0 || v < 0 || v > 2) return; m->choix[i] = v; m->tms[i] = m->t - m->depart; siTous(m, tousChoisi(m), 400); }
static void penaltyTick(Partie *P) {
	Mini *m = &P->m; botsJouent(P); if (m->t < m->finPhase) return;
	if (m->phase == J_JEU) { TOUS2(i) { float r = hasard(ALEA), p = jauge(m->tms[i]); int g = r < .4f ? 0 : r < .6f ? 1 : 2; m->gardien[i] = g; int q = m->choix[i] < 0 ? RATE : tir(p, m->choix[i], g); m->essai[i] = q; m->mien[i][m->tour - 1] = q; if (q == BUT) { points(m, i, 1); m->rec[i]++; } if (m->choix[i] >= 0 && p >= .72f && p <= .8f) m->dep[i]--; m->verdict[i] = q == BUT ? 1 : -1; eclair(m, i, m->verdict[i]); } phase(m, J_APRES, 2800); }
	else if (m->tour < 5) penaltyTour(P); else m->fini = true;
}

// ───────────── Chasse aux perles ───────────── genre : 0 perle, 1 dorée, 2 crabe
static void perlesDebut(Partie *P) { Mini *m = &P->m; m->fin = D_PERLES; m->prochaine = 500; }
static void perlesJoue(Partie *P, int i, int id) {
	Mini *m = &P->m; Taupe *o = NULL; for (int k = 0; k < MAXTAUPES; k++) if (m->taupes[k].on && m->taupes[k].id == id) o = &m->taupes[k];
	if (!o || m->t < m->bloque[i] || m->t < o->de || m->t > o->a || id >= TAUPES_ID || m->tapee[i][id]) return; m->tapee[i][id] = 1;
	if (m->t > o->a - 260) { m->bloque[i] = m->t + 1200; eclair(m, i, -2); return; }
	if (o->genre == 2) { if (m->score[i]) m->score[i]--; eclair(m, i, -1); } else { m->score[i] += o->genre ? 3 : 1; m->rec[i]++; m->dep[i]--; eclair(m, i, o->genre ? 2 : 1); } m->pts[i] = m->score[i];
}
static void perlesTick(Partie *P) {
	Mini *m = &P->m; for (int k = 0; k < MAXTAUPES; k++) if (m->taupes[k].on && m->t > m->taupes[k].a + 260) m->taupes[k].on = false;
	TOUS2(i) if (P->j[i].bot) for (int k = 0; k < MAXTAUPES; k++) { Taupe *o = &m->taupes[k]; if (o->on && o->tape[i] && m->t >= o->tape[i]) { o->tape[i] = 0; perlesJoue(P, i, o->id); } }
	if (m->t >= m->prochaine && m->t < m->fin) { int l[6], n = 0, k = 0; for (int h = 0; h < 6; h++) { bool pris = false; for (int q = 0; q < MAXTAUPES; q++) pris |= m->taupes[q].on && m->taupes[q].trou == h; if (!pris) l[n++] = h; } while (k < MAXTAUPES && m->taupes[k].on) k++;
		if (n && k < MAXTAUPES && m->taupeId < TAUPES_ID) { Taupe *o = &m->taupes[k]; memset(o, 0, sizeof *o); float r = hasard(ALEA); o->on = true; o->id = m->taupeId++; o->trou = l[entier(ALEA, 0, n - 1)]; o->genre = r < .1f ? 1 : r < .3f ? 2 : 0; o->de = m->t; o->a = m->t + (uint32_t)(fmaxf(700, 1500 - m->t / 30.f) * (.8f + hasard(ALEA) * .4f));
			TOUS2(i) if (P->j[i].bot) { float a = talent(P, i).adresse; if (o->genre == 2 ? hasard(ALEA) < a * .9f + .05f : hasard(ALEA) > a * .88f) continue; float d = botVite(P, i, 480, 90, 260, 160); if (d < o->a - o->de) o->tape[i] = m->t + (uint32_t)d; } }
		m->prochaine = m->t + (uint32_t)(fmaxf(300, 700 - m->t / 60.f) * (.7f + hasard(ALEA) * .6f)); }
	if (m->t >= m->fin) m->fini = true;
}

// ───────────── Piratage ───────────── un essai = quatre chiffres (0 à 5) sur 3 bits
int marques(const uint8_t *code, int e, int k) { int d = e >> (3 * k) & 7; if (code[k] == d) return 2; for (int q = 0; q < 4; q++) if (code[q] == d) return 1; return 0; }
static int codeHasard(uint32_t *g) { uint8_t c[6] = {0, 1, 2, 3, 4, 5}; melangeU(g, c, 6); return c[0] | c[1] << 3 | c[2] << 6 | c[3] << 9; }
static void pirateDebut(Partie *P) { Mini *m = &P->m; m->fin = D_PIRATAGE; int c = codeHasard(ALEA); for (int k = 0; k < 4; k++) m->suite[k] = c >> (3 * k) & 7; TOUS2(i) if (P->j[i].bot) m->botA[i] = (uint32_t)botVite(P, i, 5200, 900, 2500, 1500); }
static void pirateEssai(Partie *P, int i, int e) {
	Mini *m = &P->m; int n = 0, ex = 0; m->essais[i][m->index[i]++] = e; for (int k = 0; k < 4; k++) { int q = marques(m->suite, e, k); n += q; ex += q == 2; }
	if (n > m->essai[i]) { m->essai[i] = n; m->dep[i] = m->t; m->pts[i] = n; } if (ex == 4) { m->verdict[i] = 1; m->rec[i] = m->index[i]; m->pts[i] = 1e6 - m->t; } else if (m->index[i] >= 10) m->verdict[i] = -1; m->score[i] = m->index[i]; eclair(m, i, ex == 4 ? 1 : -1);
}
static void pirateJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->verdict[i] || v > 5 || m->t >= m->fin) return; if (v < 0) { if (m->nMien[i]) m->nMien[i]--; return; } for (int k = 0; k < m->nMien[i]; k++) if (m->mien[i][k] == v) return; m->mien[i][m->nMien[i]++] = v; if (m->nMien[i] < 4) return; m->nMien[i] = 0; pirateEssai(P, i, m->mien[i][0] | m->mien[i][1] << 3 | m->mien[i][2] << 6 | m->mien[i][3] << 9); }
static void pirateTick(Partie *P) {
	Mini *m = &P->m; TOUS2(i) if (P->j[i].bot && !m->verdict[i] && m->t >= m->botA[i]) { int c = codeHasard(ALEA); if (adroit(P, i, 1)) for (int e = 0; e < 400; e++) { bool ok = true; uint8_t d[4]; for (int k = 0; k < 4; k++) d[k] = c >> (3 * k) & 7; for (int q = 0; q < m->index[i] && ok; q++) for (int k = 0; k < 4; k++) ok &= marques(d, m->essais[i][q], k) == marques(m->suite, m->essais[i][q], k); if (ok) break; c = codeHasard(ALEA); } pirateEssai(P, i, c); m->botA[i] = m->t + (uint32_t)botVite(P, i, 5200, 900, 2500, 1500); }
	if (tousJuges(m) && m->fin > m->t + 1500) m->fin = m->t + 1500;
	if (m->t >= m->fin) m->fini = true;
}

// ───────────── Puzzle express, Tri éclair : mêmes questions pour tous, tirées de la graine ─────────────
static Carte puzzle(uint32_t graine, int n) {
	uint32_t g = graine * 31u + n * 7919u + 17; Carte c; for (int b = 0; b < 3; b++) { c.gauche[b][0] = entier(&g, 0, 3); c.gauche[b][1] = entier(&g, 0, 4); } c.bon = entier(&g, 0, 3);
	for (int k = 0; k < 4; k++) { bool vu; do { memcpy(c.choix[k], c.gauche, sizeof c.gauche); if (k != c.bon) { int b = entier(&g, 0, 2); if (hasard(&g) < .5f) c.choix[k][b][0] = (c.choix[k][b][0] + entier(&g, 1, 3)) % 4; else c.choix[k][b][1] = (c.choix[k][b][1] + entier(&g, 1, 4)) % 5; } vu = false; for (int q = 0; q < k; q++) vu |= !memcmp(c.choix[q], c.choix[k], sizeof c.gauche); } while (vu); }
	return c;
}
static void puzzleBot(Partie *P, int i, float plus) { Mini *m = &P->m; int b = puzzle(m->graine, m->index[i]).bon; prevoit(P, i, plus + botVite(P, i, 2400, 500, 1200, 700), adroit(P, i, .95f) ? b : (b + entier(ALEA, 1, 3)) % 4); }
static void puzzleDebut(Partie *P) { Mini *m = &P->m; m->fin = D_PUZZLE; TOUS2(i) if (P->j[i].bot) puzzleBot(P, i, 0); }
static void puzzleJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->t < m->bloque[i] || v < 0 || v > 3 || m->t >= m->fin) return; if (v == puzzle(m->graine, m->index[i]).bon) { m->index[i]++; points(m, i, 1); m->rec[i]++; m->dep[i] = m->t; eclair(m, i, 1); } else { m->bloque[i] = m->t + 1500; eclair(m, i, -1); } if (P->j[i].bot && P->reseau != INVITE) puzzleBot(P, i, m->flash[i] < 0 ? 1500 : 0); }
static void puzzleTick(Partie *P) { Mini *m = &P->m; botsJouent(P); if (m->t >= m->fin) m->fini = true; }
static int triSerie(uint32_t graine, int n, int *l) { uint32_t g = graine * 13u + n * 104729u + 5; int nb = 4 + n / 2, max = n < 3 ? 30 : n < 6 ? 99 : 199; if (nb > 8) nb = 8; for (int i = 0; i < nb; i++) { bool vu; do { l[i] = entier(&g, 1, max); vu = false; for (int q = 0; q < i; q++) vu |= l[q] == l[i]; } while (vu); } return nb; }
static int triAttendu(const int *l, int nb, int pas) { for (int i = 0; i < nb; i++) { int r = 0; for (int k = 0; k < nb; k++) r += l[k] < l[i]; if (r == pas) return l[i]; } return -1; }
static void triDebut(Partie *P) { Mini *m = &P->m; m->fin = D_TRI; TOUS2(i) { m->botA[i] = 700 + entier(ALEA, 0, 500); m->hauteur[i] = 0; } }      // index : série ; hauteur : combien sont déjà rangés
static void triJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; int l[8]; if (m->verdict[i] || m->t < m->bloque[i] || m->t >= m->fin) return; int nb = triSerie(m->graine, m->index[i], l); bool est = false; for (int k = 0; k < nb; k++) est |= l[k] == v; if (!est) return;
	if (v == triAttendu(l, nb, m->hauteur[i])) { m->hauteur[i]++; m->dep[i] = m->t; if (m->hauteur[i] >= nb) { m->index[i]++; m->hauteur[i] = 0; m->score[i] = m->rec[i] = m->index[i]; eclair(m, i, 1); if (m->index[i] >= 8) m->verdict[i] = 1; } m->pts[i] = m->verdict[i] ? 1e6 - m->t : m->index[i] * 100 + m->hauteur[i]; }
	else if (v > triAttendu(l, nb, m->hauteur[i])) { m->hauteur[i] = 0; m->bloque[i] = m->t + 600; m->pts[i] = m->index[i] * 100; eclair(m, i, -1); }
}
static void triTick(Partie *P) { Mini *m = &P->m; TOUS2(i) if (P->j[i].bot && !m->verdict[i] && m->t >= m->botA[i]) { int l[8], nb = triSerie(m->graine, m->index[i], l), av = m->index[i]; triJoue(P, i, adroit(P, i, .99f) ? triAttendu(l, nb, m->hauteur[i]) : l[entier(ALEA, 0, nb - 1)]); m->botA[i] = (m->bloque[i] > m->t ? m->bloque[i] : m->t) + (m->index[i] != av ? 500 : 0) + (uint32_t)botVite(P, i, 520, 80, 300, 230); } if (tousJuges(m) && m->fin > m->t + 600) m->fin = m->t + 600; if (m->t >= m->fin) m->fini = true; }

// ───────────── Partage du trésor ───────────── à plusieurs sur une console, chacun choisit en cachette (variante = 1 : on se passe la console)
static int coffreSuivant(const Partie *P, int i) { for (i++; i < MAXJ; i++) if (P->m.joue[i] && !P->j[i].bot) return i; return -1; }
static void tresorA(Partie *P, int i) { Mini *m = &P->m; m->aQui = i; if (i >= 0 && P->nHum > 1) m->variante = 1; else m->finPhase = m->t + (i < 0 ? 600 : 11000); }
static void tresorTour(Partie *P) { Mini *m = &P->m; nouveauTour(m); static const uint8_t V[5] = {12, 9, 7, 5, 3}; memcpy(m->suite, V, 5); melangeU(ALEA, m->suite, 5); phase(m, J_JEU, 11000); m->variante = 0;
	TOUS2(i) if (P->j[i].bot) { Talent s = talent(P, i); float g = fmaxf(.3f, 1.6f - s.adresse * .7f + (hasard(ALEA) - .5f) * s.chaos), w[5], t = 0; for (int k = 0; k < 5; k++) t += w[k] = powf(m->suite[k], g); t *= hasard(ALEA); int k = 0; while (k < 4 && (t -= w[k]) > 0) k++; prevoit(P, i, 900 + hasard(ALEA) * 3200, k); }
	if (!P->reseau) { int h = coffreSuivant(P, -1); if (h >= 0) tresorA(P, h); } }
static void tresorDebut(Partie *P) { tresorTour(P); }
static void tresorJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->phase != J_JEU || m->choix[i] >= 0 || v < 0 || v > 4 || (m->variante && !P->j[i].bot)) return; m->choix[i] = v; if (!P->reseau && !P->j[i].bot) { int h = coffreSuivant(P, i); if (h >= 0) tresorA(P, h); else m->aQui = -1; } siTous(m, tousChoisi(m), 500); }
static void tresorTick(Partie *P) {
	Mini *m = &P->m; botsJouent(P); if (m->variante || m->t < m->finPhase) return;
	if (m->phase == J_JEU) { if (!P->reseau && m->aQui >= 0) { int h = coffreSuivant(P, m->aQui); if (h >= 0) { m->choix[m->aQui] = 9; tresorA(P, h); return; } } if (!P->reseau && !tousChoisi(m)) TOUS2(i) if (P->j[i].bot && m->choix[i] < 0) { m->botPret[i] = false; tresorJoue(P, i, m->botV[i]); }
		int n[5] = {0}; TOUS2(i) if (m->choix[i] >= 0 && m->choix[i] < 5) n[m->choix[i]]++; TOUS2(i) { int c = m->choix[i], g = c >= 0 && c < 5 ? m->suite[c] / n[c] : 0; m->essai[i] = g; points(m, i, g); m->rec[i] = m->score[i]; m->verdict[i] = g > 4 ? 1 : -1; eclair(m, i, m->verdict[i]); } m->aQui = -1; phase(m, J_APRES, 4200); }
	else if (m->tour < 5) tresorTour(P); else m->fini = true;
}

// ───────────── Où est-il ? ─────────────
static bool pareil(const Avatar *a, const Avatar *b) { return !memcmp(a, b, sizeof *a); }
static void visageTour(Partie *P) {
	Mini *m = &P->m; nouveauTour(m); Avatar c = avatarHasard(ALEA); m->reponse = entier(ALEA, 0, 11); int ch = m->tour <= 2 ? 2 : 1; m->foule[m->reponse] = c;
	for (int k = 0; k < 12; k++) if (k != m->reponse) { bool vu; do { Avatar a = c, o; for (int n = 0, e = 0; n < ch && e < 60; e++) { o = avatarHasard(ALEA); int q = entier(ALEA, 0, 7); uint8_t *x = (uint8_t *)&a, *y = (uint8_t *)&o, *z = (uint8_t *)&c; if (y[q] != z[q] && x[q] == z[q]) { x[q] = y[q]; n++; } } m->foule[k] = a; vu = pareil(&a, &c); for (int q = 0; q < k; q++) vu |= pareil(&m->foule[q], &a); } while (vu); }
	phase(m, J_AVANT, 2800);
}
static void visageDebut(Partie *P) { visageTour(P); }
static void visageJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->phase != J_JEU || m->verdict[i] || v < 0 || v > 11) return; m->choix[i] = v; bool ok = v == m->reponse; m->verdict[i] = ok ? 1 : -1; if (ok) { points(m, i, prime(P, 9000)); m->rec[i]++; } m->dep[i] += ok ? m->t - m->depart : 9000; eclair(m, i, m->verdict[i]); siTous(m, tousJuges(m), 400); }
static void visageTick(Partie *P) { Mini *m = &P->m; botsJouent(P); if (m->t < m->finPhase) return; if (m->phase == J_AVANT) { phase(m, J_JEU, 9000); TOUS2(i) if (P->j[i].bot) prevoit(P, i, botVite(P, i, 3000, 600, 1500, 900), adroit(P, i, .85f) ? m->reponse : entier(ALEA, 0, 11)); } else if (m->phase == J_JEU) { TOUS2(i) if (!m->verdict[i]) { m->dep[i] += 9000; m->verdict[i] = -1; } phase(m, J_APRES, 2200); } else if (m->tour < 5) visageTour(P); else m->fini = true; }

// ───────────── Zappeur fou ───────────── mouv : numéro du zapping, nMouv : celui de la bonne chaîne
const char *CHAINES[8] = {"Pêche TV", "Cuisine+", "Sport 24", "Météo", "Karaoké", "Safari", "Espace", "Cinéma"};
static void zapTour(Partie *P) { Mini *m = &P->m; int av = m->reponse; nouveauTour(m); do m->reponse = entier(ALEA, 0, 7); while (m->reponse == av); m->mouv = -1; m->nMouv = 3 + entier(ALEA, 0, 6); m->demande = -1; phase(m, J_AVANT, 2200); }
static void zapDebut(Partie *P) { P->m.reponse = -1; zapTour(P); }
static void zapJoue(Partie *P, int i, int v) { Mini *m = &P->m; if (m->phase != J_JEU || m->verdict[i] || v < 0 || v > m->mouv) return; if (v != m->nMouv) m->verdict[i] = -1; else { m->verdict[i] = 1; m->tms[i] = m->t > m->mouvA + 80 ? m->t - m->mouvA : 80; } eclair(m, i, m->verdict[i]); if (m->mouv == m->nMouv) siTous(m, tousJuges(m), 250); }
static void zapTick(Partie *P) {
	Mini *m = &P->m; botsJouent(P); if (m->t < m->finPhase) return;
	if (m->phase == J_JEU && m->mouv == m->nMouv) { int g = -1; TOUS2(i) { if (m->verdict[i] == 1) { if (g < 0 || m->tms[i] < m->tms[g]) g = i; if (!m->rec[i] || m->tms[i] < m->rec[i]) m->rec[i] = m->tms[i]; m->dep[i] += m->tms[i]; } else { m->dep[i] += 1500; m->tms[i] = 0; } } TOUS2(i) if (partage(P) ? m->verdict[i] == 1 && m->tms[i] < 520 : i == g) points(m, i, 1); m->victime = g; phase(m, J_APRES, 2600); return; }
	if (m->phase == J_APRES) { if (m->tour < 5) zapTour(P); else m->fini = true; return; }
	int av = m->demande; m->phase = J_JEU; m->mouv++; m->mouvA = m->t; bool b = m->mouv == m->nMouv; if (b) m->demande = m->reponse; else do m->demande = entier(ALEA, 0, 7); while (m->demande == av || m->demande == m->reponse);
	m->finPhase = m->t + (b ? 1100 : (uint32_t)(fmaxf(380, 820 - m->tour * 70) * (.75f + hasard(ALEA) * .5f)));
	TOUS2(i) if (P->j[i].bot && !m->verdict[i]) { Talent s = talent(P, i); if (!b) { if (hasard(ALEA) < ((1 - s.adresse) * .5f + s.chaos * .05f) * .6f) prevoit(P, i, 200, m->mouv); } else if (hasard(ALEA) <= s.adresse) { float d = botVite(P, i, 430, 70, 220, 170); if (d < 1050) prevoit(P, i, d, m->mouv); } }
}

void vue2(Partie *P, int h) { Mini *m = &P->m; if (m->id == MG_PUZZLE) m->carte = puzzle(m->graine, m->index[h]); if (m->id == MG_TRI) m->nSerie = triSerie(m->graine, m->index[h], m->serie); }
#define L(id, nom) [id] = {nom##Debut, nom##Tick, nom##Joue}
const Jeu2 JEUX2[NB_MG] = {L(MG_AIGUILLAGES, train), L(MG_ALUNISSAGE, lune), L(MG_BAGUETTE, coupe), L(MG_BALLONS, ballons), L(MG_BOMBE, bombe), L(MG_ESCARGOTS, escargots), L(MG_GLACES, glaces), L(MG_HAIES, haies), L(MG_MEMOIRE, memo), L(MG_MOUTON, mouton),
	L(MG_OMBRES, ombres), L(MG_PAIRES, paires), L(MG_PENALTY, penalty), L(MG_PERLES, perles), L(MG_PIRATAGE, pirate), L(MG_PUZZLE, puzzle), L(MG_TRESOR, tresor), L(MG_TRI, tri), L(MG_VISAGE, visage), L(MG_ZAPPEUR, zap)};
