#include "moteur.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const FicheMini FICHES[NB_MG] = {
	{"Dégaine !", "Attends le signal, puis appuie le plus vite possible. Trois manches : le temps total le plus court gagne. Un appui trop tôt coûte cher !", "A ou touche l'écran"},
	{"Calcul express", "Résous un maximum de calculs avant la fin du temps. Une erreur ne coûte rien, mais tu passes au calcul suivant sans marquer de point.", "Touche le bon nombre"},
	{"Tape-taupe", "Tape les taupes avant qu'elles ne replongent : +1 par taupe, +3 si elle est dorée. Attention, taper un trou vide coûte 1 point !", "Tape les trous au stylet"},
	{"Chrono à l'aveugle", "Le chrono se cache au bout de 3 secondes : compte dans ta tête et appuie pile au temps demandé. 3 manches : le plus petit écart total gagne.", "A ou touche STOP"},
	{"Escalier secret", "Choisis en secret de monter de 1, 2 ou 3 marches. Si quelqu'un a choisi le même nombre, aucun de vous n'avance ! Le premier en haut des 12 marches gagne.", "Touche un nombre, ou croix et A"},
	{"Couleurs piégées", "Un mot de couleur s'affiche, écrit dans une autre couleur. Choisis la couleur de l'ENCRE, pas celle du mot ! Une erreur te bloque une seconde.", "Touche la couleur, ou X Y A B"},
	{"Gobelets mélangés", "Suis la balle des yeux pendant que les gobelets se mélangent. Bon gobelet : 2 points, et 1 de plus pour le plus rapide. 4 manches, un seul essai à chaque fois.", "Touche un gobelet, ou croix et A"},
	{"Grand tremplin", "Le skieur prend de la vitesse : saute le plus tard possible, juste avant le bout. Trop tard, c'est la chute ! 3 sauts, le plus long compte.", "A ou touche SAUTER"},
	{"Labyrinthe", "Tout le monde est dans le même labyrinthe. Guide ton pion jusqu'à la sortie : le premier sorti gagne. À la fin du temps, les plus proches de la sortie passent devant.", "Croix, stick, ou stylet"},
	{"Coup d'œil", "Des formes s'affichent quelques secondes, puis disparaissent. Combien y en avait-il ? Réponse exacte : 3 points, à un près : 1 point. 4 manches.", "Touche le bon nombre"},
	{"Va-et-vient", "Des personnages entrent et sortent de la maison. Compte bien ! À la fin, combien sont à l'intérieur ? Réponse exacte : 3 points, à un près : 1 point.", "Touche le bon nombre"},
	{"Ruée vers l'Ouest", "Des silhouettes surgissent aux fenêtres du saloon. Touche les bandits masqués (+1), mais surtout pas les habitants (-3) !", "Touche les fenêtres au stylet"},
	{"Liane folle", "Tu te balances au-dessus de la rivière. Lâche la liane quand elle part vers l'avant, à mi-hauteur. Trop tôt ou trop tard : plouf ! Le meilleur de 3 essais compte.", "A ou touche LÂCHER"},
	{"Photo souvenir", "Le modèle grimace, fait semblant... puis sourit pour de vrai, très brièvement. Prends LA photo au plus grand sourire ! Une seule photo par manche, 3 manches.", "A ou touche CLIC !"},
	{"Ressort", "Le ressort rebondit de plus en plus vite et donne de plus en plus d'élan. Appuie quand il est tout en haut : attendre rapporte plus, mais vise juste ! 3 sauts, le plus haut compte.", "A ou touche SAUTER"},
	{"Tour de cadeaux", "Un cadeau se balance en l'air. Lâche-le juste au-dessus de ta tour ! Ce qui dépasse tombe et le suivant sera plus petit. La plus haute tour gagne.", "A ou touche LÂCHER"},
	{"Aiguillages", "Suis les rails des yeux, puis règle les 3 aiguillages (en haut ou en bas) pour que le train arrive à la gare demandée. Bonne gare : 1 point, et 1 de plus pour le plus rapide ! 6 trains.", "Touche les aiguillages, puis PARTEZ !"},
	{"Alunissage", "Ta capsule tombe vers la Lune. Maintiens MOTEUR pour freiner, lâche pour tomber. Pose-toi à moins de 5 m/s : plus c'est doux, plus ça rapporte. 2 essais, le meilleur compte.", "Maintiens A ou le bouton MOTEUR"},
	{"Feu d'artifice", "La fusée monte en ralentissant, s'arrête tout en haut... puis retombe. Fais-la éclater pile au sommet ! Si elle touche le sol, c'est un pétard mouillé. 3 fusées, les points s'additionnent.", "A ou touche ÉCLATE !"},
	{"Coupe juste", "On te demande une part : la moitié, un tiers, 40 %... Fais glisser le couteau et coupe la baguette au bon endroit, à l'œil ! La part se compte depuis la gauche. 5 baguettes.", "Glisse le stylet, puis COUPER (A)"},
	{"Ballons volants", "Éclate seulement les ballons de la couleur demandée (+1). Une mauvaise couleur te coûte un point, et la couleur change souvent ! Le ballon doré vaut 3 points.", "Touche les ballons au stylet"},
	{"Patate explosive", "Une bombe passe de main en main. Si tu l'as, touche les lettres du mot dans l'ordre pour l'envoyer à quelqu'un d'autre. Celui qui l'a quand elle explose est éliminé. Le dernier debout gagne.", "Touche les lettres au stylet"},
	{"Chamboule-tout", "Le viseur va et vient devant la pyramide de boîtes : lance la balle quand il passe pile au milieu ! 6 boîtes d'un coup : 4 points de bonus. 3 lancers, les points s'additionnent.", "A ou touche LANCER"},
	{"Course d'escargots", "Tapote pour faire avancer ton escargot jusqu'à la salade ! Mais pas trop vite : au-delà de 8 appuis par seconde, il s'essouffle et s'arrête un moment. Trouve le bon rythme !", "Tapote A ou l'écran"},
	{"Cornet glacé", "Un client commande un cornet : retiens les boules dans l'ordre, de bas en haut ! Puis refais-le de mémoire. Le plus rapide marque 3 points, puis 2, puis 1. Une boule de plus à chaque commande.", "Touche les parfums"},
	{"Course de haies", "Ton coureur file tout seul : appuie pour sauter chaque haie. Trop tôt ou trop tard, tu la renverses et tu perds ton élan ! Premier au bout des 120 mètres.", "A ou touche SAUTER"},
	{"Mémo-flash", "Mémorise ce qui s'affiche : une suite à refaire dans l'ordre, ou une rangée d'objets où il faudra trouver celui qui a disparu. Ça se corse à chaque niveau, et une erreur t'élimine.", "Pavé tactile"},
	{"Drôle de mouton", "Dans le troupeau, un seul mouton n'est pas comme les autres : trouve-le vite ! Le premier marque 3 points, puis 2, puis 1. Une erreur te bloque un instant. 7 troupeaux.", "Touche le mouton au stylet"},
	{"Ombres chinoises", "Une ombre se dessine en haut : à quoi appartient-elle ? Touche la bonne image parmi les quatre. Le plus rapide marque 3 points, les autres 1. Une erreur et tu attends la suivante ! 7 ombres.", "Touche la bonne image"},
	{"Paires de fruits", "Retourne les cartes deux par deux pour retrouver les 8 paires de fruits. Tout le monde a le même jeu ! Le premier qui trouve toutes les paires gagne.", "Touche les cartes"},
	{"Pas comptés", "Le marcheur avance d'un pas régulier. Au bout de 5 pas, tout devient invisible : continue de compter dans ta tête et appuie sur STOP au nombre de pas demandé ! 3 manches.", "A ou touche STOP"},
	{"Tirs au but", "La jauge monte et descend : tire à gauche, au centre ou à droite quand elle est dans le vert. Trop faible, le gardien l'arrête mieux ; trop fort, c'est au-dessus ! Dans la zone dorée, c'est imparable. 5 tirs.", "Touche une direction (Y, X, A)"},
	{"Chasse aux perles", "Les huîtres s'ouvrent et se referment : attrape la perle (+1), ou la dorée (+3) ! Attention au crabe caché (-1), et ne te fais pas pincer quand elle se referme : ta main serait bloquée.", "Touche les huîtres au stylet"},
	{"Piratage", "Trouve le code secret de 4 chiffres (de 1 à 6, tous différents). Vert : bien placé. Orange : dans le code, mais ailleurs. Gris : absent. Le premier qui trouve gagne.", "Pavé tactile"},
	{"Puzzle express", "Chaque image est coupée en deux : trouve vite la moitié droite qui complète la gauche (mêmes formes, mêmes couleurs). Une erreur bloque ta main un court instant. 40 secondes !", "Touche la bonne moitié"},
	{"Partage du trésor", "Cinq coffres, leur contenu est écrit dessus. Chacun en choisit un en secret... mais ceux qui choisissent le même se le partagent ! 5 manches, le plus de pièces gagne.", "Touche un coffre"},
	{"Tri éclair", "Touche les nombres du plus petit au plus grand. Une erreur et la série recommence ! Le premier à finir les 8 séries gagne.", "Touche les nombres"},
	{"Où est-il ?", "Mémorise le personnage, puis retrouve-le parmi les sosies ! Le plus rapide marque 3 points, le suivant 2, les autres 1. Une erreur : rien pour cette manche. 5 manches.", "Touche son numéro"},
	{"Zappeur fou", "La télé zappe toute seule. Appuie dès que la chaîne demandée apparaît : le plus rapide marque un point. Sur une mauvaise chaîne, ta télécommande est bloquée jusqu'à la manche suivante ! 5 manches.", "A ou touche ZAP !"},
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
float gauss(uint32_t *g, float moy, float ecart) {
	float u = fmaxf(hasard(g), 1e-7f), v = hasard(g);
	return moy + ecart * sqrtf(-2 * logf(u)) * cosf(6.2831853f * v);
}
Avatar avatarHasard(uint32_t *g) {
	Avatar a = {0};
	a.corps = entier(g, 0, NB_COULEURS - 1); a.accent = entier(g, 0, NB_COULEURS - 1);
	if (a.accent == a.corps) a.accent = (a.accent + 4) % NB_COULEURS;
	a.forme = entier(g, 0, NB_FORMES - 1); a.yeux = entier(g, 0, NB_YEUX - 1); a.bouche = entier(g, 0, NB_BOUCHES - 1);
	a.chapeau = hasard(g) < .6f ? entier(g, 0, CHAPEAUX_LIBRES - 1) : 0;
	a.extra = hasard(g) < .4f ? entier(g, 0, EXTRAS_LIBRES - 1) : 0;
	a.motif = hasard(g) < .35f ? entier(g, 0, NB_MOTIFS - 1) : 0;
	return a;
}

// ───────────── Bots ─────────────
Talent talent(const Partie *P, int i) {
	static const float D[3][2] = {{.7f, .75f}, {1, .88f}, {1.35f, .96f}};
	static const float T[NB_PERSOS][3] = {{1, 1, .1f}, {1.25f, .85f, .2f}, {.75f, 1.12f, .05f}, {1, .9f, .6f}};
	if (P->tricheur == i && P->mode == MO_INTRUS) return (Talent){1.05f, .97f, .02f};
	const float *d = D[P->niveau], *t = T[P->j[i].perso];
	return (Talent){d[0] * t[0], fminf(.99f, d[1] * t[1]), t[2]};
}
#define ALEA (&P->alea)
static float borneF(float x) { return x < -1 ? -1 : x > 1 ? 1 : x; }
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
	if (m->id == MG_BANDITS) { if (!v) return; m->tapee[i][v->id] = 1; m->score[i] += v->doree ? -3 : 1; m->flash[i] = v->doree ? -1 : 1; }        // doree : c'est un habitant
	else if (v) { m->tapee[i][v->id] = 1; m->score[i] += v->doree ? 3 : 1; m->flash[i] = v->doree ? 2 : 1; }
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
	bool west = m->id == MG_BANDITS; float e = m->t; uint32_t vis = (uint32_t)(west ? fmaxf(700, 1500 - e / 30) : fmaxf(650, 1300 - e / 40));
	int libres[TROUS], n = 0, place = -1;
	for (int h = 0; h < (west ? FENETRES : TROUS); h++) { bool pris = false; for (int k = 0; k < MAXTAUPES; k++) pris |= m->taupes[k].on && m->taupes[k].trou == h; if (!pris) libres[n++] = h; }
	for (int k = 0; k < MAXTAUPES; k++) if (!m->taupes[k].on) { place = k; break; }
	if (n && place >= 0 && m->taupeId < TAUPES_ID && m->t + 300 < m->fin) {
		Taupe *t = &m->taupes[place]; memset(t, 0, sizeof *t);
		t->on = true; t->id = m->taupeId++; t->trou = libres[entier(ALEA, 0, n - 1)]; t->doree = hasard(ALEA) < (west ? .3f : .12f); t->de = m->t; t->a = m->t + vis;
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i);
			if (west ? (t->doree ? hasard(ALEA) > s.adresse * .97f : hasard(ALEA) < s.adresse * .9f) : hasard(ALEA) <= s.adresse * .92f) t->tape[i] = m->t + (uint32_t)fmaxf(220, gauss(ALEA, 560 / s.vitesse, 90 + s.chaos * 300)); }
	}
	m->prochaine = m->t + (uint32_t)((west ? fmaxf(350, 750 - e / 60) : fmaxf(380, 800 - e / 50)) * (.7f + hasard(ALEA) * .6f));
}

// ───────────── Chrono à l'aveugle et Grand tremplin : un seul appui au bon moment ─────────────
int tremplinMetres(int t, int rampe) { if (t < 0 || t > rampe) return 0; float k = (float)t / rampe; return (int)lroundf(40 + 100 * k * k * k); }
bool minuteur(int id) { return id == MG_CHRONO || id == MG_TREMPLIN || id == MG_LIANE || id == MG_PHOTO || id == MG_RESSORT || id == MG_ARTIFICE || id == MG_CHAMBOULE || id == MG_PAS; }
bool appuiSomme(int id) { return id == MG_PHOTO || id == MG_ARTIFICE || id == MG_CHAMBOULE || id == MG_PAS; }
float viseur(const Mini *m, int t) { return sinf(t * 6.2831853f / m->cible); }
int boitesTombees(const Mini *m, int t) { if (t < 0 || t > m->cible * 3) return 0; int n = (int)lroundf(6 * (1 - fabsf(viseur(m, t) - m->f0) / .55f)); return n < 0 ? 0 : n; }
float fuseeHaut(const Mini *m, int t) { float u = (float)t / m->cible; return fmaxf(0, m->f0 * (1 - (1 - u) * (1 - u))); }
#define TOUR_F 6.2831853f
#define SOMMETS 7
float lianeAngle(int t, int periode) { return .95f * sinf(t * TOUR_F / periode); }
static float rebonds(const Mini *m, float t) { return m->f0 * t + m->accel * t * t / 2; }
float ressortHaut(const Mini *m, float t) { return (1 - cosf(TOUR_F * rebonds(m, t))) / 2; }
static float sommet(const Mini *m, int k) { return (-m->f0 + sqrtf(m->f0 * m->f0 + 2 * m->accel * (k + .5f))) / m->accel; }
float sourire(const Mini *m, int t) {
	float v = 8 + 4 * sinf(t / 170.f), d = (float)(t - m->pic) / m->large; v = fmaxf(v, 100 * expf(-d * d));
	for (int i = 0; i < m->nFaux; i++) { d = (t - m->faux[i][0]) / (m->large * 1.4f); v = fmaxf(v, m->faux[i][1] * expf(-d * d)); }
	return fminf(100, v);
}
int pointsAppui(const Mini *m, int t) {
	if (t < 0) return 0;
	switch (m->id) {
		case MG_TREMPLIN: return tremplinMetres(t, m->cible);
		case MG_LIANE: { float ph = fmodf(t * TOUR_F / m->cible, TOUR_F); return ph < TOUR_F / 4 ? (int)lroundf(15 + 85 * sinf(2 * ph)) : ph < TOUR_F / 2 ? (int)lroundf(12 * sinf(ph)) : 0; }
		case MG_PHOTO: return (int)lroundf(sourire(m, t));
		case MG_RESSORT: return t > sommet(m, SOMMETS - 1) + 250 ? 0 : (int)lroundf(100 * powf(ressortHaut(m, t), 4) * (1 + .12f * (int)rebonds(m, t)));
		case MG_ARTIFICE: { if (t >= m->cible * 2) return 0; int p = (int)lroundf(100 - fabsf((float)t - m->cible) / m->cible * 160); return p < 5 ? 5 : p; }
		case MG_CHAMBOULE: { int n = boitesTombees(m, t); return n + (n == 6 ? 4 : 0); }
		case MG_PAS: { int p = (int)lroundf(100 - 40 * fabsf((float)t / m->cible - m->demande)); return p < 0 ? 0 : p; }
		default: return 0;
	}
}
int dureeAppui(const Mini *m) { return m->id == MG_ARTIFICE ? m->cible * 2 + 300 : m->id == MG_CHAMBOULE ? m->cible * 3 : m->id == MG_PAS ? (m->demande + 8) * m->cible : m->id == MG_CHRONO ? m->cible + 5000 : m->id == MG_LIANE ? m->cible * 4 : m->id == MG_PHOTO ? 8000 : m->id == MG_RESSORT ? (int)sommet(m, SOMMETS - 1) + 400 : m->cible + TREMPLIN_MARGE; }
static bool tousAppuye(const Mini *m) { for (int i = 0; i < MAXJ; i++) if (m->joue[i] && m->appui[i] < 0) return false; return true; }
static void appuiTour(Partie *P) {
	Mini *m = &P->m; m->tour++; m->phase = CH_PRET; m->finPhase = m->t + 2000;
	for (int i = 0; i < MAXJ; i++) if (m->joue[i]) m->appui[i] = -1;
	switch (m->id) {
		case MG_CHRONO: m->cible = (3 + entier(ALEA, 0, 4)) * 1000 + (hasard(ALEA) < .5f ? 500 : 0); m->finPhase = m->t + 3200; break;
		case MG_TREMPLIN: m->cible = 2200 + entier(ALEA, 0, 1199); break;
		case MG_ARTIFICE: m->cible = 1400 + entier(ALEA, 0, 1099); m->f0 = .65f + hasard(ALEA) * .33f; m->demande = entier(ALEA, 0, 5); break;
		case MG_CHAMBOULE: m->cible = 2400 - m->tour * 350 + entier(ALEA, 0, 299); m->f0 = entier(ALEA, -50, 50) / 100.f; break;
		case MG_PAS: m->cible = 420 + entier(ALEA, 0, 229); m->demande = 10 + m->tour * 3 + entier(ALEA, 0, 3); break;
		case MG_LIANE: m->cible = 2300 - m->tour * 200 + entier(ALEA, 0, 299); break;
		case MG_RESSORT: m->f0 = .0005f + hasard(ALEA) * .0002f; m->accel = 1.1e-7f + hasard(ALEA) * .5e-7f; break;
		case MG_PHOTO: m->cible = 8000; m->pic = 2200 + entier(ALEA, 0, 4799); m->large = 300 - m->tour * 40; m->nFaux = 0;
			for (int i = 0; i < 2 + m->tour; i++) { int q = 800 + entier(ALEA, 0, 6599), h = 45 + entier(ALEA, 0, 24); if (abs(q - m->pic) > 700) { m->faux[m->nFaux][0] = q; m->faux[m->nFaux++][1] = h; } } break;
	}
}
static void appuie(Mini *m, int i) { if (m->phase == CH_COURSE && m->joue[i] && m->appui[i] < 0) { m->appui[i] = (int)(m->t - m->depart); if (tousAppuye(m)) m->finPhase = m->t + (m->id == MG_CHRONO ? 300 : 1300); } }
static void appuiTick(Partie *P) {
	Mini *m = &P->m; bool chrono = m->id == MG_CHRONO;
	for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && m->phase == CH_COURSE && m->t >= m->botA[i]) appuie(m, i);
	if (m->t < m->finPhase) return;
	if (m->phase == CH_PRET) {
		m->phase = CH_COURSE; m->depart = m->t; m->finPhase = m->t + dureeAppui(m);
		float ideal = m->id == MG_LIANE ? m->cible * 1.125f : m->id == MG_PHOTO ? m->pic : m->id == MG_RESSORT ? sommet(m, 3) : m->id == MG_ARTIFICE ? m->cible : m->id == MG_CHAMBOULE ? m->cible * (1 + asinf(m->f0) / 6.2831853f) : m->id == MG_PAS ? m->cible * m->demande : m->cible - 90, large = m->id == MG_LIANE ? 130 : m->id == MG_PHOTO ? 170 : m->id == MG_RESSORT ? 45 : m->id == MG_ARTIFICE ? 170 : m->id == MG_CHAMBOULE ? 90 : m->id == MG_PAS ? 600 : 160;
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i); float t;
			if (chrono) t = fmaxf(1000, m->cible + gauss(ALEA, 0, (650 / s.adresse - 450) * (1 + s.chaos)));
			else { float e = large * (1.4f - s.adresse) * 2 * (1 + s.chaos); t = fmaxf(100, ideal + gauss(ALEA, -e * .3f, e)); }
			m->botA[i] = m->t + (uint32_t)t; }
	} else if (m->phase == CH_COURSE) {
		for (int i = 0; i < MAXJ; i++) if (m->joue[i]) {
			if (chrono) { int e = m->appui[i] < 0 ? 5000 : m->appui[i] - m->cible; m->essai[i] = e; int g = e < 0 ? -e : e; m->total[i] += g; if (!g) g = 1; if (!m->essaiMin[i] || g < m->essaiMin[i]) m->essaiMin[i] = g; m->score[i] = m->total[i]; m->pts[i] = -m->total[i]; }
			else { int d = pointsAppui(m, m->appui[i]); m->essai[i] = d; m->total[i] = appuiSomme(m->id) ? m->total[i] + d : d > m->total[i] ? d : m->total[i]; m->score[i] = m->total[i]; m->pts[i] = m->total[i]; if (d > m->rec[i]) m->rec[i] = d; m->flash[i] = d ? 1 : -1; m->flashA[i] = m->t; }
		}
		m->phase = CH_RESULTAT; m->finPhase = m->t + (chrono ? 4000 : 3000);
	} else if (m->tour < 3) appuiTour(P);
	else m->fini = true;
}

// ───────────── Labyrinthe ─────────────
static const int8_t DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};
void labDistances(Mini *m) {
	uint8_t file[LAB * LAB]; int a = 0, b = 0; memset(m->dist, 255, sizeof m->dist); m->dist[LAB * LAB - 1] = 0; file[b++] = LAB * LAB - 1;
	while (a < b) { int c = file[a++]; for (int d = 0; d < 4; d++) if (m->cases[c] >> d & 1) { int j = c + DY[d] * LAB + DX[d]; if (m->dist[j] == 255) { m->dist[j] = m->dist[c] + 1; file[b++] = j; } } }
}
static void labyrinthe(Partie *P) {
	Mini *m = &P->m; bool vu[LAB * LAB] = {true}; uint8_t pile[LAB * LAB]; int n = 1; pile[0] = 0; memset(m->cases, 0, sizeof m->cases);
	while (n) { int c = pile[n - 1], x = c % LAB, y = c / LAB, l[4], k = 0;
		for (int d = 0; d < 4; d++) { int a = x + DX[d], b = y + DY[d]; if (a >= 0 && b >= 0 && a < LAB && b < LAB && !vu[b * LAB + a]) l[k++] = d; }
		if (!k) { n--; continue; }
		int d = l[entier(ALEA, 0, k - 1)], j = (y + DY[d]) * LAB + x + DX[d]; m->cases[c] |= 1 << d; m->cases[j] |= 1 << (d + 2) % 4; vu[j] = true; pile[n++] = j; }
	for (int i = 0; i < LAB; i++) { int c = entier(ALEA, 0, LAB - 1) * LAB + entier(ALEA, 0, LAB - 2); m->cases[c] |= 1 << VERS_DROITE; m->cases[c + 1] |= 1 << VERS_GAUCHE; }      // quelques passages en plus
	labDistances(m);
	m->fin = D_LAB; m->nArr = 0;
	for (int i = 0; i < MAXJ; i++) if (m->joue[i]) { m->px[i] = m->py[i] = 0; m->arrive[i] = 0; m->pas[i] = 0; m->pts[i] = -m->dist[0]; m->score[i] = m->dist[0]; m->botA[i] = 600 + (uint32_t)(hasard(ALEA) * 400); }
}
bool labPasse(Mini *m, int i, int d) {
	if (!m->joue[i] || m->arrive[i] || m->t >= m->fin || d < 0 || d > 3 || (m->pas[i] && m->t - m->pas[i] < 70)) return false;
	int c = m->py[i] * LAB + m->px[i]; if (!(m->cases[c] >> d & 1)) return false;
	m->pas[i] = m->t; m->px[i] += DX[d]; m->py[i] += DY[d]; c = m->py[i] * LAB + m->px[i]; m->score[i] = m->dist[c]; m->pts[i] = -m->dist[c];
	if (c == LAB * LAB - 1) { m->arrive[i] = m->t; m->pts[i] = 1e6 - m->t; m->flash[i] = 1; m->flashA[i] = m->t; m->nArr++; }
	return true;
}
static void labTick(Partie *P) {
	Mini *m = &P->m; bool tous = true;
	for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && !m->arrive[i] && m->t >= m->botA[i]) { Talent s = talent(P, i); int c = m->py[i] * LAB + m->px[i], l[4], k = 0, bon = -1;
		for (int d = 0; d < 4; d++) if (m->cases[c] >> d & 1) { l[k++] = d; if (m->dist[c + DY[d] * LAB + DX[d]] < m->dist[c]) bon = d; }
		labPasse(m, i, hasard(ALEA) < s.adresse * .97f && bon >= 0 ? bon : l[entier(ALEA, 0, k - 1)]); m->botA[i] = m->t + (uint32_t)fmaxf(80, gauss(ALEA, 330 / s.vitesse, 60 + s.chaos * 200)); }
	for (int i = 0; i < MAXJ; i++) tous &= !m->joue[i] || m->arrive[i];
	if (tous && m->fin > m->t + 800) m->fin = m->t + 800;
	if (m->t >= m->fin) m->fini = true;
}

// ───────────── Coup d'œil et Va-et-vient : combien ? ─────────────
static int pointsCompte(int r, int bon) { int e = abs(r - bon); return r < 0 ? 0 : e == 0 ? 3 : e == 1 ? 1 : 0; }
static void compteTour(Partie *P) {
	Mini *m = &P->m; m->tour++; m->phase = CO_MONTRE; for (int i = 0; i < MAXJ; i++) if (m->joue[i]) m->choix[i] = -1;
	if (m->id == MG_COUPDOEIL) {
		int nb = 0; m->nFormes = 12 + m->tour * 3 + entier(ALEA, 0, 3); m->demande = entier(ALEA, 0, 3); m->finPhase = m->t + 3500;
		for (int i = 0; i < m->nFormes; i++) { Forme *f = &m->formes[i]; int x = 0, y = 0;
			for (int e = 0; e < 40; e++) { bool ok = true; x = entier(ALEA, 6, 94); y = entier(ALEA, 9, 91); for (int k = 0; k < i; k++) { float dx = (m->formes[k].x - x) * 1.5f, dy = m->formes[k].y - y; if (dx * dx + dy * dy < 210) ok = false; } if (ok) break; }
			*f = (Forme){entier(ALEA, 0, 3), x, y, entier(ALEA, 0, 5), entier(ALEA, 80, 125)}; nb += f->genre == m->demande; }
		while (nb < 2) { Forme *f = &m->formes[entier(ALEA, 0, m->nFormes - 1)]; if (f->genre != m->demande) { f->genre = m->demande; nb++; } }
		m->reponse = nb;
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i); float r = hasard(ALEA); int e = r < s.adresse * .75f ? 0 : r < s.adresse * .97f ? 1 : 2; m->botV[i] = nb + (hasard(ALEA) < .5f ? -e : e); if (m->botV[i] < 0) m->botV[i] = 0; }
	} else { m->dedans = m->depart0 = entier(ALEA, 1, 4); m->nMouv = 9 + m->tour * 4; m->mouv = 0; m->mouvA = 0; m->finPhase = m->t + 2500; for (int i = 0; i < MAXJ; i++) m->botV[i] = m->dedans; }
}
static void compteRepond(Mini *m, int i, int v) {
	if (m->phase != CO_REPOND || !m->joue[i] || m->choix[i] >= 0 || v < 0 || v > 99) return;
	m->choix[i] = v; m->dep[i] += m->id == MG_COUPDOEIL ? m->t - m->depart : 0; bool tous = true; for (int k = 0; k < MAXJ; k++) tous &= !m->joue[k] || m->choix[k] >= 0; if (tous) m->finPhase = m->t + 400;
}
static void compteTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == CO_REPOND) for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && m->t >= m->botA[i]) compteRepond(m, i, m->botV[i]);
	if (m->t < m->finPhase) return;
	if (m->phase == CO_MONTRE) {
		if (m->id == MG_VAETVIENT && m->mouv < m->nMouv) {
			m->sort = m->dedans > 0 && (m->dedans >= 9 || hasard(ALEA) < .45f); int q = hasard(ALEA) < .25f ? 2 : 1; if (m->sort && q > m->dedans) q = m->dedans;
			m->demande = q; m->dedans += m->sort ? -q : q; m->mouv++; m->mouvA = m->t; m->finPhase = m->t + (uint32_t)(fmaxf(420, 900 - m->tour * 150) * (.7f + hasard(ALEA) * .6f));
			for (int i = 0; i < MAXJ; i++) if (botJoue(P, i) && hasard(ALEA) <= talent(P, i).adresse * .985f) m->botV[i] += m->sort ? -q : q;
			return; }
		if (m->id == MG_VAETVIENT) m->reponse = m->dedans;
		m->phase = CO_REPOND; m->depart = m->t; m->finPhase = m->t + (m->id == MG_VAETVIENT ? 9000 : 8000);
		for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) { Talent s = talent(P, i); if (m->botV[i] < 0) m->botV[i] = 0; m->botA[i] = m->t + (uint32_t)fminf(7000, fmaxf(900, gauss(ALEA, 2500 / s.vitesse, 450 + s.chaos * 1200))); }
	} else if (m->phase == CO_REPOND) {
		for (int i = 0; i < MAXJ; i++) if (m->joue[i]) { int p = pointsCompte(m->choix[i], m->reponse); m->score[i] += p; m->pts[i] = m->score[i]; m->flash[i] = p ? 1 : -1; m->flashA[i] = m->t; }
		m->phase = CO_REVELE; m->finPhase = m->t + 2900;
	} else if (m->tour < (m->id == MG_VAETVIENT ? 3 : 4)) compteTour(P);
	else m->fini = true;
}

// ───────────── Tour de cadeaux ─────────────
static float cadeauPeriode(int k) { return fmaxf(950, 2300 - k * 110); }
int cadeauCentre(int k, int t) { return (int)lroundf(500 + 340 * sinf(TOUR_F * t / cadeauPeriode(k))); }
static void botCadeau(Partie *P, int i) {
	Mini *m = &P->m; Tour *o = &m->tours[i]; Talent s = talent(P, i); float per = cadeauPeriode(o->nb), mil = (o->b[o->nb][0] + o->b[o->nb][1]) / 2.f, ph = asinf(borneF((mil - 500) / 340)) / TOUR_F, mieux = 1e9f;
	for (int n = 0; n < 6; n++) { float a = (ph + n) * per, b = (.5f - ph + n) * per; if (a > 700 && a < mieux) mieux = a; if (b > 700 && b < mieux) mieux = b; }
	m->botA[i] = o->nait + (uint32_t)fmaxf(100, fminf(6800, mieux + gauss(ALEA, 0, 15 + (1 - s.adresse) * 260 + s.chaos * 60)));
}
static void cadeauLache(Partie *P, int i, int t) {
	Mini *m = &P->m; Tour *o = &m->tours[i]; if (!m->joue[i] || o->fini || t < 0 || m->t >= m->fin) return;
	int16_t *h = o->b[o->nb]; int c = cadeauCentre(o->nb, t), mil = (h[0] + h[1]) / 2, l = h[1] - h[0], g = c - l / 2, d = c + l / 2; bool par = abs(c - mil) <= 16;
	if (par) { g = h[0]; d = h[1]; } else { if (g < h[0]) g = h[0]; if (d > h[1]) d = h[1]; }
	if (d - g <= 5) { o->fini = o->tombe = true; m->flash[i] = -1; }
	else { o->nb++; o->b[o->nb][0] = g; o->b[o->nb][1] = d; m->flash[i] = par ? 2 : 1; m->score[i] = o->nb; m->pts[i] = o->nb * 1000 + (d - g); if (o->nb >= CADEAUX) o->fini = true; else { o->nait = m->t + 500; if (P->j[i].bot) botCadeau(P, i); } }
	m->flashA[i] = m->t;
}
static void cadeauxDebut(Partie *P) { Mini *m = &P->m; m->fin = D_CADEAUX; for (int i = 0; i < MAXJ; i++) if (m->joue[i]) { Tour *o = &m->tours[i]; memset(o, 0, sizeof *o); o->b[0][0] = 300; o->b[0][1] = 700; o->nait = 500; if (P->j[i].bot) botCadeau(P, i); } }
static void cadeauxTick(Partie *P) {
	Mini *m = &P->m; bool tous = true;
	for (int i = 0; i < MAXJ; i++) if (m->joue[i] && !m->tours[i].fini) { Tour *o = &m->tours[i]; tous = false; if (m->t < o->nait) continue; int t = m->t - o->nait; if (P->j[i].bot && m->t >= m->botA[i]) cadeauLache(P, i, m->botA[i] - o->nait); else if (t >= 7000) cadeauLache(P, i, 7000); }
	if (tous && m->fin > m->t + 1200) m->fin = m->t + 1200;
	if (m->t >= m->fin) m->fini = true;
}

// ───────────── Escalier secret ─────────────
// Plusieurs humains : chacun choisit à son tour, l'écran est caché entre deux joueurs et le temps ne court pas.
static int humainApres(const Partie *P, int i) { for (i++; i < MAXJ; i++) if (P->m.joue[i] && !P->j[i].bot) return i; return -1; }
static void escDonne(Partie *P, int i) {
	Mini *m = &P->m; m->aQui = i;
	if (P->reseau) { m->phase = ESC_CHOIX; m->finPhase = m->t + 7000; return; }        // chacun a sa console : tous choisissent en même temps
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
	m->choix[i] = v; if (!P->j[i].bot && !P->reseau) escDonne(P, humainApres(P, i));
}
static void escTick(Partie *P) {
	Mini *m = &P->m;
	if (m->phase == ESC_CACHE) return;                       // on attend que le joueur ait la console en main
	if (m->phase == ESC_CHOIX) {
		if (P->reseau) { bool tous = true; for (int i = 0; i < MAXJ; i++) { if (botJoue(P, i) && !m->choix[i] && m->t >= m->botA[i]) m->choix[i] = m->botV[i]; tous &= !m->joue[i] || m->choix[i]; } if (tous && m->finPhase > m->t + 700) m->finPhase = m->t + 700; }
		else if (m->aQui >= 0) {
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
	bool partage = P->nHum > 1 && !ensemble(m->id) && !P->reseau; m->nBon = 0; m->aQui = -1;
	for (int i = 0; i < MAXJ; i++) m->joue[i] = P->participe[i] && (!partage || (P->j[i].bot ? P->passe == 0 : P->humains[P->passe] == i));
	switch (m->id) {
		case MG_DEGAINE: degTour(P); break;
		case MG_CALCUL: m->fin = D_CALCUL; m->q = question(m->graine, 0); for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) botCalcul(P, i); break;
		case MG_COULEURS: m->fin = D_COULEURS; m->c = couleurs(m->graine, 0); for (int i = 0; i < MAXJ; i++) if (botJoue(P, i)) botCouleurs(P, i); break;
		case MG_TAUPES: case MG_BANDITS: m->fin = D_TAUPES; break;
		case MG_CHRONO: case MG_TREMPLIN: case MG_LIANE: case MG_PHOTO: case MG_RESSORT: case MG_ARTIFICE: case MG_CHAMBOULE: case MG_PAS: appuiTour(P); break;
		default: if (JEUX2[m->id].debut) JEUX2[m->id].debut(P); break;
		case MG_LABYRINTHE: labyrinthe(P); break;
		case MG_COUPDOEIL: case MG_VAETVIENT: compteTour(P); break;
		case MG_CADEAUX: cadeauxDebut(P); break;
		case MG_ESCALIER: escTour(P); break;
		case MG_GOBELETS: gobTour(P); break;
	}
}
static void miniTick(Partie *P) {
	switch (P->m.id) {
		case MG_DEGAINE: degTick(P); break;
		case MG_CALCUL: case MG_COULEURS: questionsTick(P); break;
		case MG_TAUPES: case MG_BANDITS: taupesTick(P); break;
		case MG_CHRONO: case MG_TREMPLIN: case MG_LIANE: case MG_PHOTO: case MG_RESSORT: case MG_ARTIFICE: case MG_CHAMBOULE: case MG_PAS: appuiTick(P); break;
		default: if (JEUX2[P->m.id].tick) JEUX2[P->m.id].tick(P); break;
		case MG_LABYRINTHE: labTick(P); break;
		case MG_COUPDOEIL: case MG_VAETVIENT: compteTick(P); break;
		case MG_CADEAUX: cadeauxTick(P); break;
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
		case MG_TAUPES: case MG_BANDITS: taupeTape(m, i, v); break;
		case MG_CHRONO: case MG_TREMPLIN: case MG_LIANE: case MG_PHOTO: case MG_RESSORT: case MG_ARTIFICE: case MG_CHAMBOULE: case MG_PAS: appuie(m, i); break;
		default: if (JEUX2[m->id].joue) JEUX2[m->id].joue(P, i, v); break;
		case MG_LABYRINTHE: labPasse(m, i, v); break;
		case MG_COUPDOEIL: case MG_VAETVIENT: compteRepond(m, i, v); break;
		case MG_CADEAUX: cadeauLache(P, i, (int)(m->t - m->tours[i].nait)); break;
		case MG_ESCALIER: if (i == m->aQui || P->reseau) escChoisit(P, i, v); break;
		case MG_GOBELETS: gobChoisit(P, i, v); break;
	}
}
void partieJoueA(Partie *P, int i, int v, int mesure) {
	Mini *m = &P->m; uint32_t t = m->t, t2 = t; if (P->etape != ET_JEU || i < 0 || i >= P->n) return;
	if (m->id == MG_DEGAINE && m->phase == DEG_GO && mesure >= 0) t2 = m->goA + mesure;
	else if (minuteur(m->id) && m->phase == CH_COURSE) t2 = m->depart + (mesure < 0 ? 0 : mesure);
	else if (m->id == MG_CADEAUX) t2 = m->tours[i].nait + (mesure < 0 ? 0 : mesure);
	else if (m->id == MG_TAUPES || m->id == MG_BANDITS || m->id == MG_LABYRINTHE || JEUX2[m->id].joue) t2 = mesure < 0 ? 0 : mesure;
	if (t2 > t) t2 = t;
	if (t - t2 > 1500) t2 = t - 1500 > t ? 0 : t - 1500;        // on ne remonte pas plus loin : au pire, un très mauvais signal
	m->t = t2; partieJoue(P, i, v); m->t = t;
}
void partieEtape(Partie *P, Etape e, uint32_t dans) { P->etape = e; P->finEtape = dans ? P->t + dans : 0; }
static bool devant(const Mini *m, int a, int b) { return m->pts[a] != m->pts[b] ? m->pts[a] > m->pts[b] : m->pts[a] && m->dep[a] < m->dep[b]; }

void partieRangs(Partie *P) {
	for (int i = 0; i < P->n; i++) { int r = 0;       // gagnants, puis score ou dernière manche tenue
		for (int k = 0; k < P->n; k++) if (k != i) r += (P->gagnant[k] && !P->gagnant[i]) || (P->gagnant[k] == P->gagnant[i] && !P->gagnant[i] && P->j[k].score > P->j[i].score);
		P->rang[i] = r; }
}
void partiePodium(Partie *P) { int g = 0; for (int i = 0; i < P->n; i++) g += P->gagnant[i]; if (!g && !P->perdu) memset(P->gagnant, 1, P->n); partieRangs(P); soireeCompte(P); partieEtape(P, ET_PODIUM, 0); }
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
void partieMini(Partie *P, uint32_t qui, int id) {
	int l[NB_MG], n = 0, tous = 0;
	for (int i = 0; i < NB_MG; i++) tous += P->choisis[i];
	for (int i = 0; i < NB_MG; i++) if ((!tous || P->choisis[i]) && (i != P->dernierMini || tous == 1)) l[n++] = i;
	P->manche++; memset(&P->m, 0, sizeof P->m); P->m.id = P->dernierMini = id >= 0 ? id : l[entier(ALEA, 0, n - 1)];
	P->nHum = P->passe = 0;
	for (int i = 0; i < MAXJ; i++) { P->participe[i] = i < P->n && (qui >> i & 1); P->gain[i] = 0; P->sorti[i] = false; P->place[i] = -1; P->record[i] = P->pret[i] = false; if (P->participe[i] && !P->j[i].bot) P->humains[P->nHum++] = i; }
	partieEtape(P, ET_REGLES, P->reseau ? 25000 : P->nHum ? 0 : 5000);
}
static void manche(Partie *P) { if (fin(P)) { partiePodium(P); return; } uint32_t q = 0; for (int i = 0; i < P->n; i++) q |= (uint32_t)enVie(P, i) << i; partieMini(P, q, -1); }
static void resultats(Partie *P) {
	int der = 0; Mini *m = &P->m;
	for (int i = 0; i < P->n; i++) if (P->participe[i]) {
		int avant = 0, pl = 0;                       // place = nombre de groupes devant
		for (int k = 0; k < P->n; k++) if (P->participe[k] && devant(m, k, i)) { bool vu = false; for (int z = 0; z < k; z++) vu |= P->participe[z] && devant(m, z, i) && !devant(m, z, k) && !devant(m, k, z); if (!vu) pl++; avant++; }
		P->place[i] = pl; if (pl > der) der = pl; (void)avant;
	}
	if (P->mode != MO_SURVIE) tableResultat(P);
	else for (int i = 0; i < P->n; i++) if (P->participe[i]) {
		if (P->regle == REGLE_VIES) { if (der > 0 && P->place[i] == der) { P->gain[i] = -1; if (--P->j[i].vies <= 0) { P->j[i].elimine = P->sorti[i] = true; P->j[i].score = P->manche; } } }
		else { P->gain[i] = P->place[i] == 0 ? 3 : P->place[i] == 1 ? 1 : 0; P->j[i].score += P->gain[i]; }
	}
	partieEtape(P, ET_RESULTATS, P->reseau ? 7000 : P->nHum ? 0 : 5000);
}
static void joue(Partie *P) { partieEtape(P, ET_JEU, 0); miniDemarre(P); }
static void passage(Partie *P) { if (P->nHum > 1 && !ensemble(P->m.id) && !P->reseau) partieEtape(P, ET_PASSE, 0); else partieEtape(P, ET_DECOMPTE, D_DECOMPTE); }

void partieSuite(Partie *P) {
	switch (P->etape) {
		case ET_REGLES: passage(P); break;
		case ET_PASSE: partieEtape(P, ET_DECOMPTE, D_DECOMPTE); break;
		case ET_RESULTATS: if (P->mode != MO_SURVIE) tableSuite(P); else manche(P); break;
		case ET_JEU: if (P->m.id == MG_ESCALIER && P->m.phase == ESC_CACHE) { P->m.phase = ESC_CHOIX; P->m.finPhase = P->m.t + 7000; } if (P->m.id == MG_TRESOR && P->m.variante) { P->m.variante = 0; P->m.finPhase = P->m.t + 11000; } break;
		default: break;
	}
}
void partieAvance(Partie *P, uint32_t dt) {
	P->t += dt;
	if (P->etape == ET_JEU) {
		P->m.t += dt; miniTick(P); partieVue(P);
		if (P->m.fini) { if (!P->reseau && P->nHum > 1 && !ensemble(P->m.id) && P->passe + 1 < P->nHum) { P->passe++; partieEtape(P, ET_PASSE, 0); } else resultats(P); }
	} else if (P->etape == ET_TABLE) tableTick(P);
	else if (P->finEtape && P->t >= P->finEtape) {
		if (P->etape == ET_DECOMPTE) joue(P); else partieSuite(P);
	}
}
void partieFinRapide(Partie *P) { for (int k = 0; k < 4000000 && P->etape != ET_PODIUM && !partieHumainsEnVie(P); k++) partieAvance(P, 20); }
int partieHumain(const Partie *P) {
	if (P->etape == ET_TABLE) return tableHumain(P);
	if (P->enLigne || P->reseau) return P->moi >= 0 && P->participe[P->moi] ? P->moi : -1;
	if (!P->nHum) return -1;
	if (ensemble(P->m.id)) return P->etape == ET_JEU ? (P->m.aQui >= 0 ? P->m.aQui : P->nHum == 1 ? P->humains[0] : -1) : P->humains[0];
	return P->humains[P->passe];
}
void partiePret(Partie *P, int i) {
	if (P->etape != ET_REGLES || i < 0 || i >= P->n) return;
	P->pret[i] = true; for (int k = 0; k < P->n; k++) if (P->participe[k] && !P->j[k].bot && !P->pret[k]) return;
	partieSuite(P);
}
void partieDevientBot(Partie *P, int i) {
	if (i < 0 || i >= P->n || P->j[i].bot) return;
	Mini *m = &P->m; P->j[i].bot = true; P->j[i].profil = -1; P->nHum = 0; for (int k = 0; k < P->n; k++) if (P->participe[k] && !P->j[k].bot) P->humains[P->nHum++] = k;
	m->botA[i] = m->t + 1500; m->botV[i] = 1 + i % 3; if (m->id == MG_CADEAUX && m->joue[i] && !m->tours[i].fini) botCadeau(P, i);
	if (P->etape == ET_REGLES) for (int k = 0; k < P->n; k++) if (P->pret[k]) { partiePret(P, k); break; }
}
void partieVue(Partie *P) {
	if (P->etape == ET_JEU && !P->enLigne) { int k = partieHumain(P); if (k >= 0) vue2(P, k); }
	Mini *m = &P->m; int h = P->moi; if (!P->reseau || h < 0 || P->etape != ET_JEU || !m->joue[h]) return;
	if (m->id == MG_CALCUL) m->q = question(m->graine, m->index[h]);
	if (m->id == MG_COULEURS) m->c = couleurs(m->graine, m->index[h]);
	if (m->id == MG_ESCALIER) m->aQui = m->phase == ESC_CHOIX && !m->choix[h] ? h : -1;
}
int partieHumainsEnVie(const Partie *P) { int n = 0; for (int i = 0; i < P->n; i++) n += enVie(P, i) && !P->j[i].bot; return n; }

// ───────────── Salon ─────────────
void partieReglages(Partie *P) {
	memset(P, 0, sizeof *P); P->moi = -1; P->regle = REGLE_VIES; P->viesDepart = 3; P->cible = 10; P->diff = P->niveau = MOYEN; P->alea = 1; P->dernierMini = P->tricheur = -1; plateauPerso(&P->rp);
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
	P->niveau = P->diff; P->tricheur = -1; P->perdu = false; if (P->mode == MO_SURVIE) manche(P); else tableDebut(P);
}
