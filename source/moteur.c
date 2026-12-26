#include "moteur.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

const FicheMini FICHES[NB_MG] = {
	{"Dégaine !", "Attends le signal, puis appuie le plus vite possible. Trois manches : le temps total le plus court gagne. Un appui trop tôt coûte cher !", "A ou touche l'écran"},
	{"Calcul express", "Résous un maximum de calculs avant la fin du temps. Une erreur ne coûte rien, mais tu passes au calcul suivant sans marquer de point.", "Pavé tactile, puis OK (ou A)"},
	{"Tape-taupe", "Tape les taupes avant qu'elles ne replongent : +1 par taupe, +3 si elle est dorée. Attention, taper un trou vide coûte 1 point !", "Tape les trous au stylet"},
	{"Chrono à l'aveugle", "Le chrono se cache au bout de 3 secondes : compte dans ta tête et appuie pile au temps demandé. 3 manches : le plus petit écart total gagne.", "A ou touche STOP"},
	{"Escalier secret", "Choisis en secret de monter de 1, 2 ou 3 marches. Si quelqu'un a choisi le même nombre, aucun de vous n'avance ! Le premier en haut des 12 marches gagne.", "Touche un nombre, ou croix et A"},
	{"Couleurs piégées", "Un mot de couleur s'affiche, écrit dans une autre couleur. Choisis la couleur de l'ENCRE, pas celle du mot ! Une erreur te bloque une seconde.", "Touche la couleur, ou X Y A B"},
	{"Gobelets mélangés", "Suis la balle des yeux pendant que les gobelets se mélangent. Bon gobelet : 2 points, et 1 de plus pour le plus rapide. 4 manches, un seul essai à chaque fois.", "Touche un gobelet, ou croix et A"},
	{"Grand tremplin", "Le skieur prend de la vitesse : saute le plus tard possible, juste avant le bout. Trop tard, c'est la chute ! 3 sauts, le plus long compte.", "A ou touche SAUTER"},
};
const char *NOMS_PERSOS[NB_PERSOS] = {"Équilibré", "Agressif", "Lent mais précis", "Glitch"};
const char *NOMS_BOTS[NB_PERSOS][4] = {
	{"Bilou", "Pompon", "Nestor", "Lulu"}, {"Turbo", "Rafale", "Crocs", "Zigzag"},
	{"Tortilla", "Prudence", "Hibou", "Pépin"}, {"Gl1tch", "Bzzt", "Err0r", "Pixou"},
};
const char *NOMS_COULEURS[5] = {"ROUGE", "BLEU", "VERT", "JAUNE", "VIOLET"};

// ───────────── Hasard ─────────────
float hasard(uint32_t *g) {                    // mulberry32, comme la version web
	uint32_t a = *g += 0x6d2b79f5u, t = a;
	t = (t ^ (t >> 15)) * (t | 1);
	t ^= t + (t ^ (t >> 7)) * (t | 61);
	return (float)((t ^ (t >> 14)) >> 8) / 16777216.0f;
}
int entier(uint32_t *g, int min, int max) { return min + (int)(hasard(g) * (max - min + 1)); }
static float gauss(uint32_t *g, float moy, float ecart) {
	float u = fmaxf(hasard(g), 1e-7f), v = hasard(g);
	return moy + ecart * sqrtf(-2 * logf(u)) * cosf(6.2831853f * v);
}
Avatar avatarHasard(uint32_t *g) {
	Avatar a = {0};
	a.corps = entier(g, 0, NB_COULEURS - 1); a.accent = entier(g, 0, NB_COULEURS - 1);
	if (a.accent == a.corps) a.accent = (a.accent + 4) % NB_COULEURS;
	a.forme = entier(g, 0, NB_FORMES - 1); a.yeux = entier(g, 0, NB_YEUX - 1); a.bouche = entier(g, 0, NB_BOUCHES - 1);
	a.chapeau = hasard(g) < .6f ? entier(g, 0, NB_CHAPEAUX - 1) : 0;
	a.extra = hasard(g) < .4f ? entier(g, 0, NB_EXTRAS - 1) : 0;
	a.motif = hasard(g) < .35f ? entier(g, 0, NB_MOTIFS - 1) : 0;
	return a;
}

// ───────────── Bots ─────────────
typedef struct { float vitesse, adresse, chaos; } Talent;
static Talent talent(const Partie *P, int i) {
	static const float D[3][2] = {{.7f, .75f}, {1, .88f}, {1.35f, .96f}};
	static const float T[NB_PERSOS][3] = {{1, 1, .1f}, {1.25f, .85f, .2f}, {.75f, 1.12f, .05f}, {1, .9f, .6f}};
	const float *d = D[P->diff], *t = T[P->j[i].perso];
	return (Talent){d[0] * t[0], fminf(.99f, d[1] * t[1]), t[2]};
}
#define ALEA (&P->alea)
static bool botJoue(const Partie *P, int i) { return P->m.joue[i] && P->j[i].bot; }

// ───────────── Dégaine ! ─────────────
static bool degTousFini(const Mini *m) { for (int i = 0; i < MAXJ; i++) if (m->joue[i] && !m->dGenre[i][m->tour - 1]) return false; return true; }
static void degTour(Partie *P) {
	Mini *m = &P->m;
	m->tour++; m->phase = DEG_ATTENTE; m->finPhase = m->t + 1500 + (uint32_t)(hasard(ALEA) * 3000); m->goA = 0;
	for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) {
		Talent s = talent(P, i); m->botA[i] = 0;
		if (hasard(ALEA) < (1 - s.adresse) * .35f + s.chaos * .08f) m->botA[i] = m->t + 400 + (uint32_t)(hasard(ALEA) * 1800);
	}
}
static void degAppui(Mini *m, int i) {
	if (m->phase == DEG_FIN || !m->joue[i] || m->dGenre[i][m->tour - 1]) return;
	int ms = (int)(m->t - m->goA); bool faux = m->phase == DEG_ATTENTE || ms < 100;
	m->dGenre[i][m->tour - 1] = faux ? DEG_FAUX : DEG_TEMPS; m->dMs[i][m->tour - 1] = faux ? 2000 : ms;
	m->flash[i] = faux ? -1 : 1; m->flashA[i] = m->t;
	if (degTousFini(m)) { m->finPhase = m->t + 300; if (m->phase == DEG_ATTENTE) m->goA = 0; }
}
static void degTick(Partie *P) {
	Mini *m = &P->m;
	for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && m->botA[i] && m->t >= m->botA[i]) { m->botA[i] = 0; degAppui(m, i); }
	if (m->t < m->finPhase) return;
	if (m->phase == DEG_ATTENTE && !degTousFini(m)) {
		m->phase = DEG_GO; m->goA = m->t; m->finPhase = m->t + 1800;
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && !m->dGenre[i][m->tour - 1]) {
			Talent s = talent(P, i);
			float ms = hasard(ALEA) < s.chaos * .5f ? 160 + hasard(ALEA) * 1000 : fmaxf(170, gauss(ALEA, 430 / s.vitesse, 60 + s.chaos * 120));
			m->botA[i] = m->t + (uint32_t)ms;
		}
	} else if (m->phase != DEG_FIN) {
		for (int i = 0; i < MAXJ; i++) if (m->joue[i]) {
			if (!m->dGenre[i][m->tour - 1]) { m->dGenre[i][m->tour - 1] = DEG_RATE; m->dMs[i][m->tour - 1] = 1500; }
			m->total[i] += m->dMs[i][m->tour - 1]; m->score[i] = m->total[i]; m->pts[i] = -m->total[i];
		}
		m->phase = DEG_FIN; m->finPhase = m->t + 2200;
	} else if (m->tour < 3) degTour(P);
	else m->fini = true;
}

// ───────────── Calcul express ─────────────
static Question question(uint32_t graine, int n) {
	uint32_t g = graine + n * 7919u; Question q = {0}; int a, b;
	for (int k = 0; k < 3; k++) hasard(&g);
	if (n < 5) { a = entier(&g, 1, 10); b = entier(&g, 1, 10); goto plus; }
	if (n < 10) {
		if (hasard(&g) < .5f) { a = entier(&g, 6, 20); b = entier(&g, 1, a - 1); goto moins; }
		a = entier(&g, 5, 25); b = entier(&g, 2, 15); goto plus;
	}
	if (n < 16) { a = entier(&g, 2, 5); b = entier(&g, 2, 10); if (hasard(&g) < .5f) { int c = a; a = b; b = c; } goto fois; }
	switch (entier(&g, 0, 2)) {
		case 0: a = entier(&g, 3, 9); b = entier(&g, 3, 9); goto fois;
		case 1: a = entier(&g, 20, 60); b = entier(&g, 5, 35); goto plus;
		default: a = entier(&g, 20, 60); b = entier(&g, 5, a - 5); goto moins;
	}
plus: snprintf(q.texte, sizeof q.texte, "%d + %d", a, b); q.reponse = a + b; return q;
moins: snprintf(q.texte, sizeof q.texte, "%d - %d", a, b); q.reponse = a - b; return q;
fois: snprintf(q.texte, sizeof q.texte, "%d × %d", a, b); q.reponse = a * b; q.fois = true; return q;
}
static void botCalcul(Partie *P, int i) {
	Mini *m = &P->m; Talent s = talent(P, i); Question q = question(m->graine, m->index[i]);
	bool ok = hasard(ALEA) < s.adresse; float dur = q.fois ? 1.4f : 1;
	m->botV[i] = q.reponse + (ok ? 0 : (hasard(ALEA) < .5f ? -1 : 1) * entier(ALEA, 1, 3));
	m->botA[i] = m->t + (uint32_t)fmaxf(700, gauss(ALEA, 2600 * dur / s.vitesse, 500 + s.chaos * 1500));
}
static void verdict(Mini *m, int i, bool ok) {
	m->flash[i] = ok ? 1 : -1; m->flashA[i] = m->t;
	if (ok) { m->score[i]++; m->pts[i] = m->score[i]; m->dep[i] = m->t; }
	m->index[i]++;
}
static void calculRepond(Partie *P, int i, int v) {
	Mini *m = &P->m; if (!m->joue[i] || m->t >= m->fin) return;
	verdict(m, i, v == question(m->graine, m->index[i]).reponse);
	if (!P->j[i].bot) m->q = question(m->graine, m->index[i]);
}

// ───────────── Couleurs piégées ─────────────
static Couleurs couleurs(uint32_t graine, int n) {
	uint32_t g = graine + n * 7919u; Couleurs c; uint8_t l[4]; int k = 2;
	for (int i = 0; i < 3; i++) hasard(&g);
	c.mot = entier(&g, 0, 4); do c.encre = entier(&g, 0, 4); while (c.encre == c.mot);
	l[0] = c.mot; l[1] = c.encre;
	int saute = entier(&g, 0, 2);
	for (int i = 0, o = 0; i < 5; i++) if (i != c.mot && i != c.encre && o++ != saute) l[k++] = i;
	for (int i = 3; i > 0; i--) { int j = entier(&g, 0, i); uint8_t x = l[i]; l[i] = l[j]; l[j] = x; }
	memcpy(c.choix, l, 4); return c;
}
static void botCouleurs(Partie *P, int i) {
	Mini *m = &P->m; Talent s = talent(P, i); Couleurs c = couleurs(m->graine, m->index[i]);
	m->botV[i] = hasard(ALEA) < s.adresse * .95f ? c.encre : c.mot;
	uint32_t base = m->bloque[i] > m->t ? m->bloque[i] : m->t;
	m->botA[i] = base + (uint32_t)fmaxf(450, gauss(ALEA, 1050 / s.vitesse, 150 + s.chaos * 500));
}
static void couleursRepond(Partie *P, int i, int v) {
	Mini *m = &P->m; if (!m->joue[i] || m->t >= m->fin || m->t < m->bloque[i]) return;
	bool ok = v == couleurs(m->graine, m->index[i]).encre;
	if (!ok) m->bloque[i] = m->t + 1000;
	verdict(m, i, ok);
	if (!P->j[i].bot) m->c = couleurs(m->graine, m->index[i]);
}
static void questionsTick(Partie *P) {          // commun à Calcul express et Couleurs piégées
	Mini *m = &P->m;
	for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && m->t >= m->botA[i] && m->t < m->fin) {
		if (m->id == MG_CALCUL) { calculRepond(P, i, m->botV[i]); botCalcul(P, i); }
		else { couleursRepond(P, i, m->botV[i]); botCouleurs(P, i); }
	}
	if (m->t >= m->fin) m->fini = true;
}

// ───────────── Tape-taupe ─────────────
static void taupeTape(Mini *m, int i, int trou) {
	if (!m->joue[i] || m->t >= m->fin) return;
	Taupe *v = NULL; bool deja = false;
	for (int k = 0; k < MAXTAUPES; k++) { Taupe *t = &m->taupes[k];
		if (t->on && t->trou == trou && m->t <= t->a + 120) { if (m->tapee[i][t->id]) deja = true; else v = t; } }
	if (v) { m->tapee[i][v->id] = 1; m->score[i] += v->doree ? 3 : 1; m->flash[i] = v->doree ? 2 : 1; }
	else if (!deja) { if (m->score[i]) m->score[i]--; m->flash[i] = -1; }
	else return;
	m->flashA[i] = m->t; m->pts[i] = m->score[i];
}
static void taupesTick(Partie *P) {
	Mini *m = &P->m;
	for (int k = 0; k < MAXTAUPES; k++) { Taupe *t = &m->taupes[k]; if (!t->on) continue;
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && t->tape[i] && m->t >= t->tape[i]) { t->tape[i] = 0; if (m->t <= t->a + 250) taupeTape(m, i, t->trou); }
		if (m->t > t->a + 250) t->on = false;
	}
	if (m->t >= m->fin) { m->fini = true; return; }
	if (m->t < m->prochaine) return;
	float e = m->t; uint32_t vis = (uint32_t)fmaxf(650, 1300 - e / 40);
	int libres[TROUS], n = 0, place = -1;
	for (int h = 0; h < TROUS; h++) { bool pris = false; for (int k = 0; k < MAXTAUPES; k++) pris |= m->taupes[k].on && m->taupes[k].trou == h; if (!pris) libres[n++] = h; }
	for (int k = 0; k < MAXTAUPES; k++) if (!m->taupes[k].on) { place = k; break; }
	if (n && place >= 0 && m->taupeId < TAUPES_ID && m->t + 300 < m->fin) {
		Taupe *t = &m->taupes[place]; memset(t, 0, sizeof *t);
		t->on = true; t->id = m->taupeId++; t->trou = libres[entier(ALEA, 0, n - 1)]; t->doree = hasard(ALEA) < .12f; t->de = m->t; t->a = m->t + vis;
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i);
			if (hasard(ALEA) <= s.adresse * .92f) t->tape[i] = m->t + (uint32_t)fmaxf(220, gauss(ALEA, 560 / s.vitesse, 90 + s.chaos * 300)); }
	}
	m->prochaine = m->t + (uint32_t)(fmaxf(380, 800 - e / 50) * (.7f + hasard(ALEA) * .6f));
}

// ───────────── Chrono à l'aveugle et Grand tremplin : un seul appui au bon moment ─────────────
int tremplinMetres(int t, int rampe) { if (t < 0 || t > rampe) return 0; float k = (float)t / rampe; return (int)lroundf(40 + 100 * k * k * k); }
static bool tousAppuye(const Mini *m) { for (int i = 0; i < MAXJ; i++) if (m->joue[i] && m->appui[i] < 0) return false; return true; }
static void appuiTour(Partie *P) {
	Mini *m = &P->m; m->tour++; m->phase = CH_PRET;
	for (int i = 0; i < MAXJ; i++) if (m->joue[i]) m->appui[i] = -1;
	if (m->id == MG_CHRONO) { m->cible = (3 + entier(ALEA, 0, 4)) * 1000 + (hasard(ALEA) < .5f ? 500 : 0); m->finPhase = m->t + 3200; }
	else { m->cible = 2200 + entier(ALEA, 0, 1199); m->finPhase = m->t + 2000; }
}
static void appuie(Mini *m, int i) { if (m->phase == CH_COURSE && m->joue[i] && m->appui[i] < 0) { m->appui[i] = (int)(m->t - m->depart); if (tousAppuye(m)) m->finPhase = m->t + (m->id == MG_CHRONO ? 300 : 1300); } }
static void appuiTick(Partie *P) {
	Mini *m = &P->m; bool chrono = m->id == MG_CHRONO;
	for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && m->phase == CH_COURSE && m->t >= m->botA[i]) appuie(m, i);
	if (m->t < m->finPhase) return;
	if (m->phase == CH_PRET) {
		m->phase = CH_COURSE; m->depart = m->t; m->finPhase = m->t + m->cible + (chrono ? 5000 : TREMPLIN_MARGE);
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i); float t;
			if (chrono) t = fmaxf(1000, m->cible + gauss(ALEA, 0, (650 / s.adresse - 450) * (1 + s.chaos)));
			else { float e = 160 * (1.4f - s.adresse) * 2 * (1 + s.chaos); t = fmaxf(100, m->cible - 90 + gauss(ALEA, -e * .3f, e)); }
			m->botA[i] = m->t + (uint32_t)t; }
	} else if (m->phase == CH_COURSE) {
		for (int i = 0; i < MAXJ; i++) if (m->joue[i]) {
			if (chrono) { int e = m->appui[i] < 0 ? 5000 : m->appui[i] - m->cible; m->essai[i] = e; int g = e < 0 ? -e : e; m->total[i] += g; if (!g) g = 1; if (!m->essaiMin[i] || g < m->essaiMin[i]) m->essaiMin[i] = g; m->score[i] = m->total[i]; m->pts[i] = -m->total[i]; }
			else { int d = tremplinMetres(m->appui[i], m->cible); m->essai[i] = d; if (d > m->total[i]) m->total[i] = d; m->score[i] = m->total[i]; m->pts[i] = m->total[i]; }
		}
		m->phase = CH_RESULTAT; m->finPhase = m->t + (chrono ? 4000 : 3000);
	} else if (m->tour < 3) appuiTour(P);
	else m->fini = true;
}

// ───────────── Escalier secret ─────────────
// Plusieurs humains : chacun choisit à son tour, l'écran est caché entre deux joueurs et le temps ne court pas.
static int humainApres(const Partie *P, int i) { for (i++; i < MAXJ; i++) if (P->m.joue[i] && !P->j[i].bot) return i; return -1; }
static void escDonne(Partie *P, int i) {
	Mini *m = &P->m; m->aQui = i;
	if (i < 0) { m->phase = ESC_CHOIX; m->finPhase = m->t + 700; return; }
	m->phase = P->nHum > 1 ? ESC_CACHE : ESC_CHOIX; m->finPhase = m->t + 7000;
}
static void escTour(Partie *P) {
	Mini *m = &P->m; int nb = 0;
	uint8_t vus[4] = {0}; if (m->tour) for (int i = 0; i < MAXJ; i++) if (m->joue[i]) vus[m->choix[i]]++;
	m->tour++;
	for (int i = 0; i < MAXJ; i++) { m->choix[i] = 0; m->coince[i] = false; }
	int pop = 1; for (int k = 2; k <= 3; k++) if (vus[k] > vus[pop]) pop = k;
	for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i); int c = entier(ALEA, 1, 3), reste = MARCHES - m->hauteur[i]; nb++;
		if (hasard(ALEA) < s.adresse * .6f && c == pop) c = c % 3 + 1;
		if (reste <= 3 && hasard(ALEA) < s.adresse * .5f) c = reste;
		m->botV[i] = c; m->botA[i] = m->t + (uint32_t)fminf(5500, fmaxf(600, gauss(ALEA, 2600 / s.vitesse, 600 + s.chaos * 1500))); }
	(void)nb; escDonne(P, humainApres(P, -1));
}
static void escChoisit(Partie *P, int i, int v) {
	Mini *m = &P->m; if (m->phase != ESC_CHOIX || !m->joue[i] || v < 1 || v > 3 || m->choix[i]) return;
	m->choix[i] = v; if (!P->j[i].bot) escDonne(P, humainApres(P, i));
}
static void escTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == ESC_CACHE) return;                       // on attend que le joueur ait la console en main
	if (m->phase == ESC_CHOIX) {
		if (m->aQui >= 0) {
			for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && !m->choix[i] && m->t >= m->botA[i]) m->choix[i] = m->botV[i];
			if (m->t >= m->finPhase) escChoisit(P, m->aQui, 1);
			return;
		}
		if (m->t < m->finPhase) return;
		int c[4] = {0};
		for (int i = 0; i < MAXJ; i++) if (m->joue[i]) { if (!m->choix[i]) m->choix[i] = P->j[i].bot ? m->botV[i] : 1; c[m->choix[i]]++; }
		for (int i = 0; i < MAXJ; i++) if (m->joue[i]) {
			m->coince[i] = c[m->choix[i]] > 1;
			if (!m->coince[i]) { m->hauteur[i] += m->choix[i]; if (m->hauteur[i] > MARCHES) m->hauteur[i] = MARCHES; }
			m->score[i] = m->hauteur[i]; m->pts[i] = m->hauteur[i];
		}
		m->phase = ESC_REVELE; m->finPhase = m->t + 2600;
	} else if (m->t >= m->finPhase) {
		bool haut = m->tour >= 14; for (int i = 0; i < MAXJ; i++) haut |= m->joue[i] && m->hauteur[i] >= MARCHES;
		if (haut) m->fini = true; else escTour(P);
	}
}

// ───────────── Gobelets mélangés ─────────────
static const int GOB[4][3] = {{3, 5, 680}, {3, 8, 520}, {4, 8, 470}, {5, 10, 420}};
static void gobScores(Partie *P) {
	Mini *m = &P->m;
	for (int i = 0; i < MAXJ; i++) if (P->participe[i]) m->score[i] = 0;
	for (int r = 0; r < 4; r++) { int prem = -1;
		for (int i = 0; i < MAXJ; i++) if (P->participe[i] && m->gOk[i][r] > 0) { m->score[i] += 2; if (prem < 0 || m->gT[i][r] < m->gT[prem][r]) prem = i; }
		if (prem >= 0) m->score[prem]++; }
	for (int i = 0; i < MAXJ; i++) if (P->participe[i]) m->pts[i] = m->score[i];
}
static void gobTour(Partie *P) {
	Mini *m = &P->m; const int *r = GOB[m->tour++]; int n = 0;
	m->gobelets = r[0]; m->nEch = r[1]; m->msEch = r[2];
	while (n < m->nEch) { int a = entier(ALEA, 0, r[0] - 1), b = (a + 1 + entier(ALEA, 0, r[0] - 2)) % r[0];
		if (n && ((m->ech[n - 1][0] == a && m->ech[n - 1][1] == b) || (m->ech[n - 1][0] == b && m->ech[n - 1][1] == a))) continue;
		m->ech[n][0] = a; m->ech[n++][1] = b; }
	m->balle = m->reponse = entier(ALEA, 0, r[0] - 1);
	for (int k = 0; k < n; k++) m->reponse = m->reponse == m->ech[k][0] ? m->ech[k][1] : m->reponse == m->ech[k][1] ? m->ech[k][0] : m->reponse;
	for (int i = 0; i < MAXJ; i++) if (m->joue[i]) m->choix[i] = -1;
	m->phase = GOB_MONTRE; m->finPhase = m->t + 2400;
}
static void gobChoisit(Partie *P, int i, int v) {
	Mini *m = &P->m; if (m->phase != GOB_CHOIX || !m->joue[i] || m->choix[i] >= 0 || v < 0 || v >= m->gobelets) return;
	m->choix[i] = v; m->gOk[i][m->tour - 1] = v == m->reponse ? 1 : -1; m->gT[i][m->tour - 1] = m->t - m->depart;
	bool tous = true; for (int k = 0; k < MAXJ; k++) tous &= !m->joue[k] || m->choix[k] >= 0;
	if (tous) m->finPhase = m->t + 400;
}
static void gobTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == GOB_CHOIX) for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && m->t >= m->botA[i]) gobChoisit(P, i, m->botV[i]);
	if (m->t < m->finPhase) return;
	if (m->phase == GOB_MONTRE) { m->phase = GOB_MELANGE; m->depart = m->t; m->finPhase = m->t + m->nEch * m->msEch + 150; }
	else if (m->phase == GOB_MELANGE) {
		m->phase = GOB_CHOIX; m->depart = m->t; m->finPhase = m->t + 6000;
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i);
			bool ok = hasard(ALEA) < s.adresse - (m->tour - 1) * .12f;
			m->botV[i] = ok ? m->reponse : (m->reponse + 1 + entier(ALEA, 0, m->gobelets - 2)) % m->gobelets;
			m->botA[i] = m->t + (uint32_t)fminf(5000, fmaxf(450, gauss(ALEA, 1300 / s.vitesse, 350 + s.chaos * 600))); }
	} else if (m->phase == GOB_CHOIX) { m->phase = GOB_REVELE; m->finPhase = m->t + 2300; gobScores(P);
		for (int i = 0; i < MAXJ; i++) if (m->joue[i]) { m->flash[i] = m->choix[i] == m->reponse ? 1 : -1; m->flashA[i] = m->t; } }
	else if (m->tour < 4) gobTour(P);
	else m->fini = true;
}
float gobeletX(const Mini *m, int gob, float *z) {
	int p = gob, fait = 0; float k = 0; *z = 0;
	if (m->phase == GOB_MELANGE) { uint32_t t = m->t - m->depart; fait = t / m->msEch; if (fait < m->nEch) k = (float)(t % m->msEch) / m->msEch; else fait = m->nEch; }
	else if (m->phase > GOB_MELANGE) fait = m->nEch;
	for (int e = 0; e < fait; e++) p = p == m->ech[e][0] ? m->ech[e][1] : p == m->ech[e][1] ? m->ech[e][0] : p;
	if (m->phase != GOB_MELANGE || fait >= m->nEch) return p;
	int a = m->ech[fait][0], b = m->ech[fait][1]; if (p != a && p != b) return p;
	float e = k * k * (3 - 2 * k); *z = sinf(e * 3.14159265f) * (p == a ? 1 : -1);
	return p + ((p == a ? b : a) - p) * e;
}

// ───────────── Déroulé d'une manche ─────────────
static bool enVie(const Partie *P, int i) { return i < P->n && !P->j[i].elimine; }
static void miniDemarre(Partie *P) {            // au début de chaque passage
	Mini *m = &P->m;
	m->t = 0; m->tour = 0; m->phase = 0; m->fini = false; m->fin = 0; m->prochaine = 600; m->taupeId = 0;
	memset(m->taupes, 0, sizeof m->taupes); m->graine = (uint32_t)(hasard(ALEA) * 1e6f) * 977u + P->manche;
	bool partage = P->nHum > 1 && m->id != MG_ESCALIER;
	for (int i = 0; i < MAXJ; i++) m->joue[i] = P->participe[i] && (!partage || (P->j[i].bot ? P->passe == 0 : P->humains[P->passe] == i));
	switch (m->id) {
		case MG_DEGAINE: degTour(P); break;
		case MG_CALCUL: m->fin = D_CALCUL; m->q = question(m->graine, 0); for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) botCalcul(P, i); break;
		case MG_COULEURS: m->fin = D_COULEURS; m->c = couleurs(m->graine, 0); for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) botCouleurs(P, i); break;
		case MG_TAUPES: m->fin = D_TAUPES; break;
		case MG_CHRONO: case MG_TREMPLIN: appuiTour(P); break;
		case MG_ESCALIER: escTour(P); break;
		case MG_GOBELETS: gobTour(P); break;
	}
}
static void miniTick(Partie *P) {
	switch (P->m.id) {
		case MG_DEGAINE: degTick(P); break;
		case MG_CALCUL: case MG_COULEURS: questionsTick(P); break;
		case MG_TAUPES: taupesTick(P); break;
		case MG_CHRONO: case MG_TREMPLIN: appuiTick(P); break;
		case MG_ESCALIER: escTick(P); break;
		case MG_GOBELETS: gobTick(P); break;
	}
}
void partieJoue(Partie *P, int i, int v) {
	Mini *m = &P->m; if (P->etape != ET_JEU || m->fini || i < 0 || i >= P->n || !m->joue[i]) return;
	switch (m->id) {
		case MG_DEGAINE: degAppui(m, i); break;
		case MG_CALCUL: calculRepond(P, i, v); break;
		case MG_COULEURS: couleursRepond(P, i, v); break;
		case MG_TAUPES: taupeTape(m, i, v); break;
		case MG_CHRONO: case MG_TREMPLIN: appuie(m, i); break;
		case MG_ESCALIER: if (i == m->aQui) escChoisit(P, i, v); break;
		case MG_GOBELETS: gobChoisit(P, i, v); break;
	}
}
static void etape(Partie *P, Etape e, uint32_t dans) { P->etape = e; P->finEtape = dans ? P->t + dans : 0; }
static bool devant(const Mini *m, int a, int b) { return m->pts[a] != m->pts[b] ? m->pts[a] > m->pts[b] : m->pts[a] && m->dep[a] < m->dep[b]; }

void partieRangs(Partie *P) {
	for (int i = 0; i < P->n; i++) { int r = 0;       // gagnants, puis score ou dernière manche tenue
		for (int k = 0; k < P->n; k++) if (k != i) r += (P->gagnant[k] && !P->gagnant[i]) || (P->gagnant[k] == P->gagnant[i] && !P->gagnant[i] && P->j[k].score > P->j[i].score);
		P->rang[i] = r; }
}
static void podium(Partie *P) { partieRangs(P); etape(P, ET_PODIUM, 0); }
static bool fin(Partie *P) {
	int vivants = 0, mieux = 0; for (int i = 0; i < P->n; i++) if (enVie(P, i)) { vivants++; if (P->j[i].score > mieux) mieux = P->j[i].score; }
	memset(P->gagnant, 0, sizeof P->gagnant);
	if (P->regle == REGLE_VIES) {
		if (vivants > 1) return false;
		for (int i = 0; i < P->n; i++) P->gagnant[i] = vivants ? enVie(P, i) : P->place[i] == 0;
	} else {
		if (vivants > 1 && mieux < P->cible) return false;
		for (int i = 0; i < P->n; i++) P->gagnant[i] = enVie(P, i) && (vivants <= 1 || P->j[i].score == mieux);
	}
	return true;
}
static void manche(Partie *P) {
	if (fin(P)) { podium(P); return; }
	int l[NB_MG], n = 0, tous = 0;
	for (int i = 0; i < NB_MG; i++) tous += P->choisis[i];
	for (int i = 0; i < NB_MG; i++) if ((!tous || P->choisis[i]) && (i != P->dernierMini || tous == 1)) l[n++] = i;
	P->manche++; memset(&P->m, 0, sizeof P->m); P->m.id = P->dernierMini = l[entier(ALEA, 0, n - 1)];
	P->nHum = P->passe = 0;
	for (int i = 0; i < MAXJ; i++) { P->participe[i] = enVie(P, i); P->gain[i] = 0; P->sorti[i] = false; P->place[i] = -1; P->record[i] = false; if (P->participe[i] && !P->j[i].bot) P->humains[P->nHum++] = i; }
	etape(P, ET_REGLES, P->nHum ? 0 : 5000);
}
static void resultats(Partie *P) {
	int der = 0; Mini *m = &P->m;
	for (int i = 0; i < P->n; i++) if (P->participe[i]) {
		int avant = 0, pl = 0;                       // place = nombre de groupes devant
		for (int k = 0; k < P->n; k++) if (P->participe[k] && devant(m, k, i)) { bool vu = false; for (int z = 0; z < k; z++) vu |= P->participe[z] && devant(m, z, i) && !devant(m, z, k) && !devant(m, k, z); if (!vu) pl++; avant++; }
		P->place[i] = pl; if (pl > der) der = pl; (void)avant;
	}
	for (int i = 0; i < P->n; i++) if (P->participe[i]) {
		if (P->regle == REGLE_VIES) { if (der > 0 && P->place[i] == der) { P->gain[i] = -1; if (--P->j[i].vies <= 0) { P->j[i].elimine = P->sorti[i] = true; P->j[i].score = P->manche; } } }
		else { P->gain[i] = P->place[i] == 0 ? 3 : P->place[i] == 1 ? 1 : 0; P->j[i].score += P->gain[i]; }
	}
	etape(P, ET_RESULTATS, P->nHum ? 0 : 5000);
}
static void joue(Partie *P) { etape(P, ET_JEU, 0); miniDemarre(P); }
static void passage(Partie *P) { if (P->nHum > 1 && P->m.id != MG_ESCALIER) etape(P, ET_PASSE, 0); else etape(P, ET_DECOMPTE, D_DECOMPTE); }

void partieSuite(Partie *P) {
	switch (P->etape) {
		case ET_REGLES: passage(P); break;
		case ET_PASSE: etape(P, ET_DECOMPTE, D_DECOMPTE); break;
		case ET_RESULTATS: manche(P); break;
		case ET_JEU: if (P->m.id == MG_ESCALIER && P->m.phase == ESC_CACHE) { P->m.phase = ESC_CHOIX; P->m.finPhase = P->m.t + 7000; } break;
		default: break;
	}
}
void partieAvance(Partie *P, uint32_t dt) {
	P->t += dt;
	if (P->etape == ET_JEU) {
		P->m.t += dt; miniTick(P);
		if (P->m.fini) { if (P->nHum > 1 && P->m.id != MG_ESCALIER && P->passe + 1 < P->nHum) { P->passe++; etape(P, ET_PASSE, 0); } else resultats(P); }
	} else if (P->finEtape && P->t >= P->finEtape) {
		if (P->etape == ET_DECOMPTE) joue(P); else partieSuite(P);
	}
}
void partieFinRapide(Partie *P) { for (int k = 0; k < 4000000 && P->etape != ET_PODIUM && !partieHumainsEnVie(P); k++) partieAvance(P, 20); }
int partieHumain(const Partie *P) {
	if (P->enLigne) return P->moi >= 0 && P->participe[P->moi] ? P->moi : -1;
	if (!P->nHum) return -1;
	if (P->m.id == MG_ESCALIER) return P->etape == ET_JEU ? (P->m.aQui >= 0 ? P->m.aQui : P->nHum == 1 ? P->humains[0] : -1) : P->humains[0];
	return P->humains[P->passe];
}
int partieHumainsEnVie(const Partie *P) { int n = 0; for (int i = 0; i < P->n; i++) n += enVie(P, i) && !P->j[i].bot; return n; }

// ───────────── Salon ─────────────
void partieReglages(Partie *P) {
	memset(P, 0, sizeof *P); P->moi = -1; P->regle = REGLE_VIES; P->viesDepart = 3; P->cible = 10; P->diff = MOYEN; P->alea = 1; P->dernierMini = -1;
	for (int i = 0; i < NB_MG; i++) P->choisis[i] = true;
}
int partieAjoute(Partie *P, const char *nom, Avatar av, bool bot, int perso, int profil) {
	if (P->n >= MAXJ) return -1;
	Joueur *j = &P->j[P->n]; memset(j, 0, sizeof *j); snprintf(j->nom, sizeof j->nom, "%s", nom); j->av = av; j->bot = bot; j->perso = perso; j->profil = profil;
	return P->n++;
}
void partieRetire(Partie *P, int i) { if (i < 0 || i >= P->n) return; for (; i + 1 < P->n; i++) P->j[i] = P->j[i + 1]; P->n--; }
void partieAjouteBot(Partie *P) {
	int p = P->n % NB_PERSOS, k = entier(ALEA, 0, 3);
	for (int e = 0; e < 16; e++) { const char *nom = NOMS_BOTS[(p + e / 4) % NB_PERSOS][(k + e) % 4]; bool pris = false;
		for (int i = 0; i < P->n; i++) pris |= !strcmp(P->j[i].nom, nom);
		if (!pris) { Avatar a = avatarHasard(ALEA);
			for (int essai = 0; essai < 20; essai++) { bool meme = false; for (int i = 0; i < P->n; i++) meme |= P->j[i].av.corps == a.corps; if (!meme) break; a.corps = (a.corps + 1) % NB_COULEURS; }
			if (a.accent == a.corps) a.accent = (a.accent + 4) % NB_COULEURS;
			partieAjoute(P, nom, a, true, (p + e / 4) % NB_PERSOS, -1); return; } }
}
void partieLance(Partie *P, uint32_t graine) {
	P->alea = graine; P->manche = 0; P->t = 0; P->dernierMini = -1;
	for (int i = 0; i < P->n; i++) { P->j[i].vies = P->regle == REGLE_VIES ? P->viesDepart : 0; P->j[i].score = 0; P->j[i].elimine = false; }
	manche(P);
}
