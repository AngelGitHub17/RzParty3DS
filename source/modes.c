// Les modes de RzParty autres que Survie. Un mini-jeu, puis une étape ET_TABLE (P->tb) qui dit ce qui se passe entre deux mini-jeux.
// Règles reprises de packages/server/src/game/modes. Pour ajouter un mode : son nom dans Mode (moteur.h), sa fiche dans MODES, ses quatre fonctions
// (debut, resultat, suite, tick/joue) ici, son écran dans ecrans3.c, sa lecture en ligne dans ligne3.h.
#include "outilsmodes.h"
const FicheMode MODES[NB_MODES] = {
	{"Survie", "Des mini-jeux à la chaîne, le dernier debout gagne.", {"Les mini-jeux s'enchaînent sans plateau.", "Le dernier perd une vie (ou le premier marque des points, selon le réglage).", "Il ne reste qu'un joueur : il a gagné !"}, {0}, ""},
	{"Jeu libre", "Vous choisissez chaque mini-jeu.", {"Le chef choisit le mini-jeu suivant dans la liste.", "3, 2 ou 1 point selon la place.", "Le plus de points après la dernière manche gagne."}, {5, 10, 15}, "%d manches"},
	{"Bataille", "Soleil contre Lune, au tir à la corde.", {"Deux équipes sont formées.", "Après chaque mini-jeu, l'équipe la mieux classée tire la corde d'un cran.", "La première qui amène le foulard de son côté gagne."}, {3, 5, 7}, "%d crans"},
	{"Parcours solo", "Un parcours à franchir contre les bots.", {"Chaque étape est un mini-jeu contre les bots.", "Il faut finir assez bien classé, sinon une vie s'envole.", "Franchis toutes les étapes avec tes 3 vies !"}, {6, 10, 0}, "%d étapes"},
	{"Défis", "Tous ensemble contre les bots, pour le record.", {"À chaque mini-jeu, votre meilleur joueur doit battre le meilleur bot.", "Réussi : des points et un multiplicateur. Raté : un cœur en moins.", "Allez le plus loin possible !"}, {3, 5, 0}, "%d cœurs"},
	{"Grande Roue", "Tourne la roue, vise la banque.", {"Chacun part avec 500 médailles et tourne la roue à son tour.", "Elle donne, prend, ou lance une bataille dont la banque est l'enjeu.", "Après la Bataille finale, le plus riche gagne."}, {5, 10, 15}, "%d tours"},
	{"Paires cachées", "Un jeu de mémoire où les cartes bougent.", {"Retourne deux personnages à ton tour.", "Même couleur : une paire, et tu rejoues. Sinon, tu perds un cœur.", "Le plus de paires à la fin gagne."}, {6, 10, 14}, "%d tours"},
	{"Bingo des copains", "Un bingo de personnages, à toucher vite.", {"Choisis ta grille de 16 personnages.", "Quand un personnage sort, touche-le avant la boule suivante.", "La première ligne de 4 gagne."}, {0}, ""},
	{"Quiz entre amis", "Qui connaît le mieux ses amis ?", {"Un joueur répond en secret à une question sur lui.", "Les autres devinent sa réponse.", "Un point par bonne réponse, le plus de points gagne."}, {5, 8, 12}, "%d questions"},
	{"Tic-tac-boum", "Désamorce, passe la bombe, respire.", {"Réussis la consigne affichée pour passer la bombe.", "Une erreur raccourcit la mèche.", "Le moins de BOUM à la fin gagne."}, {3, 5, 8}, "%d bombes"},
	{"Plateau", "La grande course, avec pièces, objets et raccourcis.", {"Un mini-jeu décide de l'ordre, puis chacun lance le dé à son tour.", "Les cases donnent ou prennent des pièces ; la boutique vend des objets.", "Le premier arrivé au bout du plateau gagne le défi final... et la partie !"}, {30, 45, 60, 80, 100}, "%d cases"},
	{"Bombe à mots", "Un mot de la catégorie, vite, avant l'explosion.", {"Celui qui tient la bombe donne un mot de la catégorie.", "Le mot est accepté : la bombe passe au voisin.", "Elle explose dans tes mains : un BOUM. Le moins de BOUM gagne."}, {3, 5, 8}, "%d bombes"},
	{"Test d'amitié", "Mesurez votre complicité, duo par duo.", {"Répondez en secret aux mêmes questions.", "Plus deux joueurs répondent pareil, plus leur duo monte.", "Le taux d'amitié de chaque duo est révélé à la fin."}, {5, 10, 15}, "%d questions"},
	{"L'intrus", "Un tricheur se cache parmi vous.", {"À chaque mini-jeu, un joueur reçoit en secret de quoi tricher.", "Ensuite, chacun désigne celui qu'il soupçonne.", "Bon soupçon : +2. Tricheur jamais repéré : +3."}, {3, 5, 7}, "%d manches"},
	{"Trios", "Rassemble trois personnages de la même couleur.", {"Un mini-jeu décide de l'ordre pour se servir au centre.", "Échange un de tes personnages pour former des rangées.", "Une rangée vaut 3 points, deux d'un coup 10."}, {4, 6, 8}, "%d tours"},
	{"Bateau d'équilibre", "Embarquez tout le monde sans chavirer.", {"Un mini-jeu donne à chacun un personnage, petit si on a bien joué.", "Pose-le sur la vergue de sa couleur, en gardant l'équilibre.", "Embarquez assez de monde sans faire chavirer le bateau."}, {15, 20, 0}, "%d marins"},
	{"Baratin", "Invente un mensonge crédible, démasque la vérité.", {"Une phrase vraie mais étonnante, avec un trou : invente de quoi le remplir.", "Tout est mélangé avec la vraie réponse : vote pour celle que tu crois.", "2 points pour la vraie, 1 point par joueur que tu as piégé."}, {5, 8, 12}, "%d phrases"},
	{"Gribouillis", "Dessine un mot secret, fais-le deviner aux autres.", {"Choisis un mot et dessine-le au stylet. Ni lettres, ni chiffres !", "Les autres devinent ; des lettres se dévoilent peu à peu.", "Plus on trouve vite, plus on marque. Le dessinateur aussi."}, {1, 2, 3}, "%d par joueur"},
	{"Cris en folie", "Attrape la console qui fait le bon cri.", {"Montez le son et posez vos 3DS au milieu de la table.", "Une bête s'affiche : attrape la console qui pousse son cri.", "Touche ton visage dessus. Le premier au score gagne."}, {3, 5, 7}, "%d points"},
	{"Cache-cache", "Une vraie partie de cache-cache avec les consoles.", {"Les autres ferment les yeux, le cacheur cache les 3DS (ouvertes !).", "Chaque console sonne toutes les 10 secondes.", "Trouvez-les toutes avant la fin du temps."}, {1, 2, 0}, "%d tours"},
	{"Tour du monde", "Le tour du globe à la recherche de photos-souvenirs.", {"Un mini-jeu rapporte des pièces, puis chacun joue une carte.", "Arrête-toi pile sur une destination à la une, avec 10 pièces.", "Le plus de photos à la fin gagne."}, {6, 10, 15}, "%d tours"},
	{"Île aux défis", "La course au sommet, avec six défis et un volcan.", {"Un mini-jeu donne l'ordre et un dé bonus aux meilleurs.", "On avance de case en case ; six défis barrent la route.", "Au sommet, il faut faire 6 ou plus pour briser la statue."}, {0}, ""},
	{"Grande Kermesse", "Achète des stands, fais payer les visiteurs.", {"Lance les dés et achète les stands libres où tu t'arrêtes.", "Quand un autre s'arrête chez toi, il te paie.", "Après le dernier tour, le plus riche gagne."}, {8, 12, 16}, "%d tours"}};
int modeOption(const Partie *P) { if (P->mode == MO_PLATEAU && P->rp.perso) return P->rp.cases; return MODES[P->mode].choix[P->opt[P->mode] % 5]; }
const char *modeManque(const Partie *P) { if (P->n < 2) return "Il faut 2 joueurs"; if ((P->mode == MO_SOLO || P->mode == MO_DEFIS) && humains(P) == P->n) return "Il faut un bot"; if (P->mode == MO_CRIS || P->mode == MO_CACHE) { if (!P->reseau && !P->enLigne) return "Il faut plusieurs 3DS"; if (humains(P) < 2) return "Il faut 2 humains"; } return NULL; }
int tableHumain(const Partie *P) {
	if (P->enLigne || P->reseau) return P->moi; if (T->aQui >= 0) return P->j[T->aQui].bot ? -1 : T->aQui;
	int h = -1, n = 0; TOUS(i) if (!P->j[i].bot) { h = i; n++; } return n == 1 ? h : -1;
}

// ───────────── Jeu libre ─────────────
static void libreChoix(Partie *P) { if (T->tour >= modeOption(P)) { gagnants(P, false); return; } T->aQui = 0; TOUS(i) if (!P->j[i].bot) { T->aQui = i; break; } if (P->reseau) T->aQui = P->j[0].bot ? T->aQui : 0; phase(P, 0, delai(P, T->aQui, 45000, 2500)); }
static void libreJoue(Partie *P, int i, int v) { if (i != T->aQui || v >= NB_MG) return; T->tour++; partieMini(P, tousMasque(P), v < 0 ? -1 : v); T->joues[P->m.id] = 1; }
static void libreResultat(Partie *P) { TOUS(i) if (P->participe[i]) { P->gain[i] = P->place[i] < 3 ? 3 - P->place[i] : 0; P->j[i].score += P->gain[i]; } }

// ───────────── Bataille ───────────── valeur : place du foulard, négatif côté Soleil
static void batailleSuite(Partie *P) { int b = modeOption(P); if (abs(T->valeur) >= b) { TOUS(i) P->gagnant[i] = T->equipe[i] == (T->valeur > 0); partiePodium(P); return; } T->aQui = -1; phase(P, 0, T->tour ? 5000 : 7000); }
static void batailleResultat(Partie *P) {
	int pt[2] = {0}, nb[2] = {0}; TOUS(i) if (P->participe[i]) { pt[T->equipe[i]] += P->n - devant(P, i); nb[T->equipe[i]]++; } float a = (float)pt[0] / (nb[0] ? nb[0] : 1), b = (float)pt[1] / (nb[1] ? nb[1] : 1);
	T->val2 = a == b ? -1 : b > a; T->options[0] = (int)lroundf(a * 10); T->options[1] = (int)lroundf(b * 10); if (T->val2 < 0) return; T->valeur += T->val2 ? 1 : -1; TOUS(i) if (T->equipe[i] == T->val2) { P->gain[i] = 1; P->j[i].score++; }
}

// ───────────── Parcours solo ───────────── tour : étape en cours, val2 : place à atteindre
static bool enCourse(const Partie *P, int i) { return !P->j[i].bot && P->j[i].vies > 0 && P->j[i].score < modeOption(P); }
static void soloSuite(Partie *P) {
	int e = 99, nb = 0, but = modeOption(P); TOUS(i) { if (enCourse(P, i) && P->j[i].score + 1 < e) e = P->j[i].score + 1; nb += P->j[i].bot || enCourse(P, i); }
	if (e == 99) { int m = -1; TOUS(i) if (!P->j[i].bot) { int v = P->j[i].score * 10 + P->j[i].vies; if (v > m) m = v; } TOUS(i) P->gagnant[i] = !P->j[i].bot && P->j[i].score * 10 + P->j[i].vies == m; partiePodium(P); return; }
	float t = (float)e / but; T->tour = e; P->niveau = t <= .34f ? FACILE : t <= .7f ? MOYEN : DIFFICILE; T->val2 = t <= .5f ? (nb + 1) / 2 : 1; T->aQui = -1; phase(P, 0, 6000);
}
static void soloResultat(Partie *P) { TOUS(i) if (P->participe[i] && !P->j[i].bot && P->j[i].score + 1 == T->tour) { if (devant(P, i) < T->val2) { P->gain[i] = 1; P->j[i].score++; T->choix[i] = 1; } else { P->gain[i] = -1; T->choix[i] = -1; if (--P->j[i].vies <= 0) P->j[i].elimine = P->sorti[i] = true; } } }

// ───────────── Défis ───────────── valeur : cœurs, val2 : score de l'équipe
int defisMulti(int s) { return s >= 6 ? 40 : 10 + s * 5; }
static void defisSuite(Partie *P) { if (T->valeur <= 0) { int m = 0; TOUS(i) if (!P->j[i].bot && P->j[i].score > m) m = P->j[i].score; TOUS(i) P->gagnant[i] = !P->j[i].bot && P->j[i].score == m; partiePodium(P); return; } P->niveau = T->reussis < 3 ? FACILE : T->reussis < 6 ? MOYEN : DIFFICILE; T->aQui = -1; phase(P, 0, 5500); }
static void defisResultat(Partie *P) {
	int b = 99, n = 0; TOUS(i) if (P->j[i].bot && P->participe[i] && P->place[i] < b) b = P->place[i]; TOUS(i) n += !P->j[i].bot && P->participe[i] && P->place[i] < b; T->tour++; T->options[1] = defisMulti(T->serie);
	if (n) { T->options[0] = (100 + 50 * n) * defisMulti(T->serie) / 10; T->val2 += T->options[0]; T->serie++; T->reussis++; T->verdict = 1; TOUS(i) if (!P->j[i].bot && P->place[i] < b) { P->gain[i] = 1; P->j[i].score++; } }
	else { T->options[0] = 0; T->valeur--; T->serie = 0; T->verdict = -1; TOUS(i) if (!P->j[i].bot) { P->gain[i] = -1; P->j[i].vies = T->valeur; } }
}

// ───────────── Roue des médailles ───────────── valeur : la banque ; moteur : ce qui suit l'annonce (0 joueur suivant, 1 mini-jeu)
static const Case SEG[12] = {{RG_GAIN, 300, "+300", 0x2DB866}, {RG_PERTE, 300, "-300", 0xF0483E}, {RG_MOITIE, 0, "La moitié", 0xB52A22}, {RG_BANQUE, 500, "Banque +500", 0x2F7BEF}, {RG_BANQUE, 600, "Banque +600", 0x1F5FC4}, {RG_BANQUE, 800, "Banque +800", 0x183F8A}, {RG_MULTI, 2, "Banque x2", 0x9257E8}, {RG_MULTI, 3, "Banque x3", 0x6B33C9}, {RG_BATAILLE, 0, "Bataille", 0xF2B705}, {RG_SEUL, 0, "1 contre tous", 0xFF8A1F}, {RG_DUEL, 0, "Duel", 0xF25FA8}, {RG_CHANCE, 0, "Chance", 0x18BDBD}};
const char *CHANCES[3] = {"Rien", "Moitié de la banque", "Toute la banque !"};
const Case *roueCases(int ph, int *n) {           // même disposition que wheel.ts : les plus nombreuses d'abord, à intervalles réguliers
	static const uint8_t Q[4][10][2] = {{{3, 8}, {6, 2}, {7, 1}, {0, 5}, {1, 3}, {8, 3}}, {{3, 3}, {4, 3}, {6, 1}, {7, 1}, {0, 5}, {2, 3}, {11, 1}, {8, 3}, {9, 1}, {10, 1}}, {{4, 2}, {5, 2}, {6, 3}, {7, 1}, {0, 2}, {2, 4}, {11, 1}, {8, 3}, {9, 1}, {10, 3}}, {{4, 3}, {5, 4}, {0, 6}, {2, 5}, {8, 4}}};
	static Case r[4][24]; static int nb[4]; ph &= 3;
	if (!nb[ph]) { int t = 0, o[10], no = 0; for (int i = 0; i < 10 && Q[ph][i][1]; i++) { o[no++] = i; t += Q[ph][i][1]; } for (int i = 1; i < no; i++) for (int k = i; k > 0 && Q[ph][o[k]][1] > Q[ph][o[k - 1]][1]; k--) { int z = o[k]; o[k] = o[k - 1]; o[k - 1] = z; }
		int8_t s[24]; memset(s, -1, sizeof s); float dec = 0; for (int i = 0; i < no; i++) { int q = Q[ph][o[i]][1]; for (int k = 0; k < q; k++) { int p = (int)floorf(dec + (float)(k * t) / q) % t; while (s[p] >= 0) p = (p + 1) % t; s[p] = Q[ph][o[i]][0]; } dec += 1.7f; } for (int i = 0; i < t; i++) r[ph][i] = SEG[s[i]]; nb[ph] = t; }
	*n = nb[ph]; return r[ph];
}
int rouePhase(const Partie *P) { int n = modeOption(P), t = T->tour; return t > n ? 3 : t <= (int)lroundf(n * .4f) ? 0 : t <= (int)lroundf(n * .7f) ? 1 : 2; }
static void rouePlus(Partie *P, int i, int n) { P->j[i].score = P->j[i].score + n < 0 ? 0 : P->j[i].score + n; }
static void banque(Partie *P, int n) { T->valeur = n < 0 ? 0 : n > 99999 ? 99999 : n; }
static void rouePrepare(Partie *P);
static void roueTour(Partie *P) { int av = rouePhase(P), n = modeOption(P); T->tour++; if (T->tour > n && T->tour - n > (n < 10 ? n : 10)) { T->tour--; T->finale = true; T->bataille = RG_BATAILLE; T->aQui = 0; rouePrepare(P); return; } T->segment = -1; T->bataille = 0; T->vedette = -1; T->aQui = -1; phase(P, RO_TOUR, T->tour > 1 && rouePhase(P) != av ? 4500 : 2200); }
static void roueSuivant(Partie *P) { T->bataille = 0; T->segment = -1; if (++T->vedette >= P->n) { roueTour(P); return; } T->aQui = T->vedette; phase(P, RO_LANCE, delai(P, T->aQui, 20000, 1200)); }
static void roueDit(Partie *P, int suite, const char *f, int n) { snprintf(T->texte, sizeof T->texte, f, n); T->moteur = suite; phase(P, RO_RESULTAT, suite ? 3200 : 2600); }
static void rouePrepare(Partie *P) {              // une bataille : sur les dernières roues, le dernier du classement choisit le mini-jeu
	snprintf(T->texte, sizeof T->texte, T->bataille == RG_SEUL ? "joue seul contre tous ! La banque (%d) est en jeu." : T->finale ? "déclenche la Bataille finale ! La banque (%d) est en jeu." : "déclenche une Bataille ! La banque (%d) est en jeu.", T->valeur); T->options[0] = -1; T->nOpt = 0;
	if (T->bataille == RG_BATAILLE && rouePhase(P) >= 2 && P->n > 2) { uint8_t l[NB_MG]; int n = 0, d = 0; for (int i = 0; i < NB_MG; i++) if (P->choisis[i]) l[n++] = i; melange(ALEA, l, n); TOUS(i) if (P->j[i].score < P->j[d].score) d = i; if (n > 1) { for (int k = 0; k < 3 && k < n; k++) T->options[T->nOpt++] = l[k]; T->aQui = d; phase(P, RO_JEU, delai(P, d, 15000, 2400)); return; } }
	T->moteur = 1; phase(P, RO_RESULTAT, 3200);
}
static void roueDuel(Partie *P, int adv) { T->bataille = RG_DUEL; T->seul = T->vedette; T->adv = adv; T->options[0] = -1; snprintf(T->texte, sizeof T->texte, "défie %s en duel !", P->j[adv].nom); T->moteur = 1; phase(P, RO_RESULTAT, 2600); }
static void roueArrete(Partie *P) {
	int n, i = T->vedette, p; const Case *c = &roueCases(rouePhase(P), &n)[T->segment];
	switch (c->genre) {
		case RG_GAIN: p = c->v < T->valeur ? c->v : T->valeur; rouePlus(P, i, p); banque(P, T->valeur - p); roueDit(P, 0, p ? "gagne %d médailles de la banque !" : "devait gagner... mais la banque est vide !", p); break;
		case RG_PERTE: p = c->v < P->j[i].score ? c->v : P->j[i].score; rouePlus(P, i, -p); banque(P, T->valeur + p); roueDit(P, 0, p ? "perd %d médailles, qui partent à la banque." : "n'a rien à perdre... ouf !", p); break;
		case RG_MOITIE: p = P->j[i].score / 2; rouePlus(P, i, -p); banque(P, T->valeur + p); roueDit(P, 0, p ? "perd la moitié de ses médailles : %d à la banque !" : "n'a plus rien à perdre...", p); break;
		case RG_BANQUE: banque(P, T->valeur + c->v); roueDit(P, 0, "ajoute %d médailles à la banque !", c->v); break;
		case RG_MULTI: banque(P, T->valeur * c->v); roueDit(P, 0, c->v == 2 ? "double la banque : elle contient %d médailles !" : "triple la banque : elle contient %d médailles !", T->valeur); break;
		case RG_CHANCE: T->chance = entier(ALEA, 0, 2); phase(P, RO_CHANCE, 3200); break;
		case RG_DUEL: T->aQui = i; phase(P, RO_DUEL, delai(P, i, 15000, 2400)); break;
		default: T->bataille = c->genre; T->seul = i; if (T->tour > modeOption(P) && c->genre == RG_BATAILLE) T->finale = true; rouePrepare(P);
	}
}
static void roueJoue(Partie *P, int i, int v) {
	if (i != T->aQui) return;
	if (T->phase == RO_LANCE) { int n; roueCases(rouePhase(P), &n); T->segment = entier(ALEA, 0, n - 1); T->lances++; phase(P, RO_TOURNE, 3800); }
	else if (T->phase == RO_DUEL) { if (v < 0) { v = -1; TOUS(k) if (k != i && (v < 0 || P->j[k].score > P->j[v].score)) v = k; } if (v < P->n && v != i) roueDuel(P, v); }
	else if (T->phase == RO_JEU) { if (v < 0) v = entier(ALEA, 0, T->nOpt - 1); if (v < T->nOpt) { T->options[0] = T->options[v]; T->moteur = 1; T->aQui = T->vedette < P->n ? T->vedette : 0; phase(P, RO_RESULTAT, 2200); } }
}
static void roueTick(Partie *P) {
	if (!T->fin || P->t < T->fin) return;
	switch (T->phase) {
		case RO_TOUR: roueSuivant(P); break; case RO_LANCE: case RO_DUEL: case RO_JEU: roueJoue(P, T->aQui, -1); break; case RO_TOURNE: roueArrete(P); break;
		case RO_CHANCE: { int g = T->valeur * T->chance / 2; rouePlus(P, T->vedette, g); banque(P, T->valeur - g); roueDit(P, 0, g ? "tente sa chance... et remporte %d médailles !" : "tente sa chance... mais ne gagne rien !", g); break; }
		default: if (T->moteur) partieMini(P, T->bataille == RG_DUEL ? 1u << T->seul | 1u << T->adv : tousMasque(P), T->options[0]); else roueSuivant(P);
	}
}
static void rouePaie(Partie *P, uint32_t qui) { int n = __builtin_popcount(qui), p = n ? T->valeur / n : 0; TOUS(i) if (qui >> i & 1) { P->gain[i] = p; rouePlus(P, i, p); } banque(P, T->valeur - p * n); }
static void roueResultat(Partie *P) {
	uint32_t g = 0; if (T->bataille == RG_DUEL) { if (P->place[T->seul] < P->place[T->adv]) { int p = P->j[T->adv].score / 2; rouePlus(P, T->adv, -p); rouePlus(P, T->seul, p); P->gain[T->seul] = p; P->gain[T->adv] = -p; } return; }
	if (T->bataille == RG_SEUL) { float m = 0; TOUS(i) if (i != T->seul) m += P->place[i]; m /= P->n - 1; float s = P->place[T->seul]; if (s < m) g = 1u << T->seul; else if (s > m) g = tousMasque(P) & ~(1u << T->seul); if (g) rouePaie(P, g); return; }
	TOUS(i) g |= (uint32_t)(P->place[i] == 0) << i; if (__builtin_popcount(g) < P->n) rouePaie(P, g);
}

// ───────────── Paires cachées ───────────── trouve : -1 cachée ; mem : quels bots se souviennent de la carte
static int pairesReste(const Partie *P) { int n = 0; for (int k = 0; k < VISAGES; k++) n += T->trouve[k] < 0; return n; }
static void pairesAttend(Partie *P) { phase(P, PA_RETOURNE, delai(P, T->aQui, 20000, 1200)); }
static void pairesTour(Partie *P) { if (!pairesReste(P)) { gagnants(P, false); return; } T->aQui = T->vedette; T->coeurs = 1 + T->bonus[T->aQui]; T->bonus[T->aQui] = 0; T->nRet = 0; T->verdict = 0; pairesAttend(P); }
static void pairesBouge(Partie *P) {
	int l[VISAGES], n = 0; for (int k = 0; k < VISAGES; k++) if (T->trouve[k] < 0) l[n++] = k; if (n < 4 || hasard(ALEA) < .35f) return; int a = l[entier(ALEA, 0, n - 1)], b; do b = l[entier(ALEA, 0, n - 1)]; while (b == a);
	Avatar v = T->pers[a]; T->pers[a] = T->pers[b]; T->pers[b] = v; T->bouge[a] = T->bouge[b] = 1; uint8_t ma = T->mem[a], mb = T->mem[b]; T->mem[a] = T->mem[b] = 0; TOUS(i) if (hasard(ALEA) < (P->j[i].perso == PRECIS ? .9f : .6f)) { T->mem[a] |= mb & 1 << i; T->mem[b] |= ma & 1 << i; }
}
static int pairesBot(Partie *P, int i) {
	int l[VISAGES], n = 0, inc[VISAGES], ni = 0; float r = !P->j[i].bot ? 0 : P->j[i].perso == GLITCH ? .35f : ((float[3]){.45f, .7f, .92f})[P->niveau];
	for (int k = 0; k < VISAGES; k++) if (T->trouve[k] < 0 && !(T->nRet && T->ret[0] == k)) { l[n++] = k; if (!(T->mem[k] >> i & 1)) inc[ni++] = k; }
	if (T->nRet) { for (int k = 0; k < n; k++) if (T->mem[l[k]] >> i & 1 && T->pers[l[k]].corps == T->pers[T->ret[0]].corps && hasard(ALEA) < r) return l[k]; }
	else for (int k = 0; k < n; k++) if (T->mem[l[k]] >> i & 1 && hasard(ALEA) < r) for (int q = 0; q < n; q++) if (q != k && T->mem[l[q]] >> i & 1 && T->pers[l[q]].corps == T->pers[l[k]].corps) return l[k];
	return ni ? inc[entier(ALEA, 0, ni - 1)] : l[entier(ALEA, 0, n - 1)];
}
static void pairesJoue(Partie *P, int i, int v) {
	if (T->phase != PA_RETOURNE || i != T->aQui || v < 0 || v >= VISAGES || T->trouve[v] >= 0 || (T->nRet && T->ret[0] == v)) return;
	T->ret[T->nRet++] = v; T->mem[v] = 0xFF; if (T->nRet < 2) { pairesAttend(P); return; }
	bool ok = T->pers[T->ret[0]].corps == T->pers[v].corps; T->verdict = ok ? 1 : -1; if (ok) { T->trouve[v] = T->trouve[T->ret[0]] = i; P->j[i].score++; } else T->coeurs--; phase(P, PA_MONTRE, 1800);
}
static void pairesTick(Partie *P) {
	if (!T->fin || P->t < T->fin) return;
	if (T->phase == PA_ANNONCE) { pairesTour(P); return; } if (T->phase == PA_RETOURNE) { pairesJoue(P, T->aQui, pairesBot(P, T->aQui)); return; }
	T->nRet = 0; if (!pairesReste(P)) { gagnants(P, false); return; } if (T->verdict > 0 || T->coeurs > 0) { T->verdict = 0; pairesAttend(P); return; }
	memset(T->bouge, 0, sizeof T->bouge); if (++T->vedette >= P->n) { T->vedette = 0; if (T->tour >= modeOption(P)) { gagnants(P, false); return; } T->tour++; if ((T->tour - 1) % 3 == 0) { partieMini(P, tousMasque(P), -1); return; } }
	pairesBouge(P); T->aQui = T->vedette; T->verdict = 0; phase(P, PA_ANNONCE, 1500);
}
static void pairesDebut(Partie *P) {
	uint8_t c[VISAGES]; for (int k = 0; k < VISAGES; k++) { c[k] = k / 2; T->trouve[k] = -1; } melange(ALEA, c, VISAGES); for (int k = 0; k < VISAGES; k++) { Avatar a = avatarHasard(ALEA); a.corps = c[k]; if (a.accent == a.corps) a.accent = (a.corps + 5) % NB_COULEURS; T->pers[k] = a; } T->tour = 1; T->aQui = 0; phase(P, PA_ANNONCE, 2500);
}

// ───────────── Bingo des copains ───────────── sac : 0 à 23 un personnage, 99 un mini-jeu ; aChoisir : qui peut encore cocher une case
static const uint8_t LIGNES[10][4] = {{0, 1, 2, 3}, {4, 5, 6, 7}, {8, 9, 10, 11}, {12, 13, 14, 15}, {0, 4, 8, 12}, {1, 5, 9, 13}, {2, 6, 10, 14}, {3, 7, 11, 15}, {0, 5, 10, 15}, {3, 6, 9, 12}};
bool ligneFaite(uint16_t c, int *manque) { int m = 4; for (int l = 0; l < 10; l++) { int n = 0; for (int k = 0; k < 4; k++) n += !(c >> LIGNES[l][k] & 1); if (n < m) m = n; } if (manque) *manque = m; return !m; }
static int caseDe(const Partie *P, int i, int v) { for (int k = 0; k < 16; k++) if (T->grille[i][k] == v && !(T->coche[i] >> k & 1)) return k; return -1; }
static bool lotoPersonne(const Partie *P) { TOUS(i) if (caseDe(P, i, T->tire) >= 0) return false; return true; }
static void lotoTire(Partie *P) {
	T->aChoisir = 0; T->aQui = -1; memset(T->botA, 0, sizeof T->botA); if (T->nSac <= 0) { gagnants(P, false); return; } T->tire = T->sac[--T->nSac]; T->lances++; if (T->tire > 90) { phase(P, LO_MINIJEU, 3200); return; }
	T->sortis |= 1u << T->tire; phase(P, LO_TIRAGE, 5500);
	TOUS(i) if (caseDe(P, i, T->tire) >= 0 && P->j[i].bot) { float rate = P->j[i].perso == GLITCH ? .2f : ((float[3]){.12f, .05f, .01f})[P->niveau]; if (hasard(ALEA) < rate) continue; botPlusTard(P, i, P->j[i].perso == AGRESSIF ? 600 : P->j[i].perso == PRECIS ? 2600 : 900 + (int)(hasard(ALEA) * 1800), -2); }
}
static bool lotoGagne(Partie *P) { bool g = false; TOUS(i) { P->gagnant[i] = ligneFaite(T->coche[i], NULL); g |= P->gagnant[i]; } if (g) { T->tire = -1; phase(P, LO_FIN, 3000); } return g; }
static void lotoCoche(Partie *P, int i, int k) { T->coche[i] |= 1 << k; P->j[i].score++; T->choix[i] = k; }
static int lotoMieux(const Partie *P, int i) { int m = -1, s = -1; for (int k = 0; k < 16; k++) if (!(T->coche[i] >> k & 1)) for (int l = 0; l < 10; l++) { int n = 0; bool la = false; for (int q = 0; q < 4; q++) { la |= LIGNES[l][q] == k; n += T->coche[i] >> LIGNES[l][q] & 1; } if (la && n > s) { s = n; m = k; } } return m; }
static void lotoApres(Partie *P) { if (T->aChoisir || lotoGagne(P)) return; T->tire = -1; phase(P, LO_TIRAGE, 1200); }
static void lotoJoue(Partie *P, int i, int v) {        // v : grille choisie, case touchée, ou -2 pour un bot qui coche le personnage sorti
	if (T->phase == LO_GRILLES) { if (T->choix[i] >= 0 || v < 0 || v >= MAXJ) return; TOUS(k) if (T->choix[k] == v) return; T->choix[i] = v; bool tous = true; TOUS(k) tous &= T->choix[k] >= 0; if (partage(P)) { T->aQui = -1; TOUS(k) if (!P->j[k].bot && T->choix[k] < 0) { T->aQui = k; break; } } if (tous) { T->aQui = -1; T->fin = P->t + 1500; } return; }
	if (T->phase == LO_TIRAGE && T->tire >= 0) { int k = caseDe(P, i, T->tire); if (k < 0 || (v >= 0 && v != k)) return; lotoCoche(P, i, k); if (!lotoGagne(P) && lotoPersonne(P) && T->fin > P->t + 1600) T->fin = P->t + 1600; return; }
	if (T->phase == LO_CASE && T->aChoisir >> i & 1 && v < 16) { if (v < 0) v = lotoMieux(P, i); if (v < 0 || T->coche[i] >> v & 1) return; lotoCoche(P, i, v); T->aChoisir &= ~(1 << i); if (partage(P)) { T->aQui = -1; TOUS(k) if (T->aChoisir >> k & 1 && !P->j[k].bot) { T->aQui = k; break; } } T->pas++; lotoApres(P); }
}
static void lotoTick(Partie *P) {
	for (int i = 0; i < P->n; i++) if (T->botA[i] && P->t >= T->botA[i]) { T->botA[i] = 0; int v = T->botV[i]; if (T->phase == LO_GRILLES) { bool pris; do { v = entier(ALEA, 0, MAXJ - 1); pris = false; TOUS(k) pris |= T->choix[k] == v; } while (pris); } lotoJoue(P, i, v); }
	if (!T->fin || P->t < T->fin) return;
	switch (T->phase) {
		case LO_GRILLES: { uint8_t g[MAXJ][16]; TOUS(i) if (T->choix[i] < 0) for (int v = 0; v < MAXJ && T->choix[i] < 0; v++) { bool pris = false; TOUS(k) pris |= T->choix[k] == v; if (!pris) T->choix[i] = v; } memcpy(g, T->grille, sizeof g); TOUS(i) { memcpy(T->grille[i], g[(int)T->choix[i]], 16); T->choix[i] = -1; } T->tire = -1; T->aQui = -1; phase(P, LO_TIRAGE, 2500); break; }
		case LO_TIRAGE: lotoTire(P); break; case LO_MINIJEU: partieMini(P, tousMasque(P), -1); break;
		case LO_CASE: TOUS(i) if (T->aChoisir >> i & 1) { lotoJoue(P, i, -1); if (T->phase != LO_CASE) break; } break; default: partiePodium(P);
	}
}
static void lotoResultat(Partie *P) { TOUS(i) if (P->place[i] == 0 && T->coche[i] != 0xFFFF) P->gain[i] = 1; }
static void lotoSuite(Partie *P) {
	T->aChoisir = 0; bool h = false; TOUS(i) if (P->gain[i]) { T->aChoisir |= 1 << i; h |= !P->j[i].bot; } if (!T->aChoisir) { lotoTire(P); return; } T->aQui = -1; TOUS(i) if (T->aChoisir >> i & 1) { if (P->j[i].bot) botPlusTard(P, i, 1500 + i * 200, -1); else if (T->aQui < 0 && partage(P)) T->aQui = i; }
	phase(P, LO_CASE, h ? P->reseau ? 15000 : 0 : 3500);
}
static void lotoDebut(Partie *P) {
	uint8_t l[VISAGES]; uint32_t vu[4] = {0}; for (int k = 0; k < VISAGES; k++) { Avatar a; do a = avatarHasard(ALEA); while (vu[a.forme] >> a.corps & 1); vu[a.forme] |= 1u << a.corps; T->pers[k] = a; l[k] = T->sac[k] = k; } for (int k = 24; k < 34; k++) T->sac[k] = 99; melange(ALEA, T->sac, 34); T->nSac = 34; T->tire = -1;
	for (int g = 0; g < MAXJ; g++) { melange(ALEA, l, VISAGES); memcpy(T->grille[g], l, 16); } T->aQui = partage(P) ? suivantHumain(P, -1) : -1; phase(P, LO_GRILLES, P->reseau ? 25000 : humains(P) ? 0 : 2500); TOUS(i) if (P->j[i].bot) botPlusTard(P, i, 700 + i * 500, 0);
}

// ───────────── Quiz entre amis ─────────────
static void quizA(Partie *P, int i) { T->aQui = i; if (i >= 0) phase(P, QU_CACHE, 0); }
static void quizTour(Partie *P) {
	if (T->tour >= modeOption(P)) { gagnants(P, false); return; } T->vedette = T->tour % P->n; T->question = T->questions[T->tour % 30]; T->tour++; memset(T->botA, 0, sizeof T->botA); TOUS(i) { T->choix[i] = -1; if (P->j[i].bot) botPlusTard(P, i, 1250 + (int)(hasard(ALEA) * 2500), entier(ALEA, 0, 3)); }
	T->aQui = -1; phase(P, QU_REPOND, P->reseau ? 20000 : humains(P) ? 0 : 6000); if (partage(P)) quizA(P, P->j[T->vedette].bot ? suivantHumain(P, -1) : T->vedette);
}
static void quizJoue(Partie *P, int i, int v) {
	if (T->phase == QU_CACHE && i == T->aQui) { phase(P, QU_REPOND, 0); return; } if (T->phase != QU_REPOND || v < 0 || v > 3 || T->choix[i] >= 0) return; T->choix[i] = v;
	if (partage(P) && i == T->aQui) { int s = -1; TOUS(k) if (!P->j[k].bot && T->choix[k] < 0) { s = k; break; } if (s >= 0) { quizA(P, s); return; } T->aQui = -1; TOUS(k) if (T->choix[k] < 0) T->botA[k] = P->t; }
	TOUS(k) if (T->choix[k] < 0) return; T->fin = P->t + 600;
}
static void quizTick(Partie *P) {
	TOUS(i) if (T->botA[i] && P->t >= T->botA[i] && T->phase == QU_REPOND) { T->botA[i] = 0; quizJoue(P, i, T->botV[i]); } if (!T->fin || P->t < T->fin) return;
	if (T->phase == QU_REVELE) { quizTour(P); return; } int v = T->choix[T->vedette]; TOUS(i) { P->gain[i] = 0; } if (v >= 0) TOUS(i) if (i != T->vedette && T->choix[i] == v) { P->gain[i]++; P->gain[T->vedette]++; } TOUS(i) P->j[i].score += P->gain[i]; T->aQui = -1; phase(P, QU_REVELE, 5000);
}

// ───────────── Tic-tac-boum ───────────── score : nombre de BOUM, le moins gagne
bool tacheOk(const Table *t, int v) { return t->tache == TA_MAINTIENS ? v >= 2000 && v <= 3400 : v == t->cible; }
static void tacheDonne(Partie *P, int i) {
	T->aQui = i; T->tache = entier(ALEA, 0, 4); uint8_t l[8]; for (int k = 0; k < 8; k++) l[k] = k;
	switch (T->tache) { case TA_FIL: melange(ALEA, l, 5); T->nElem = 3 + entier(ALEA, 0, 1); break; case TA_SYMBOLE: melange(ALEA, l, 8); T->nElem = 6; break; case TA_ORDRE: T->nElem = 4 + entier(ALEA, 0, 1); melange(ALEA, l, T->nElem); break; default: T->nElem = 0; }
	memcpy(T->elem, l, 8); T->cible = T->tache == TA_COMPTE ? 3 + entier(ALEA, 0, 4) : T->tache == TA_ORDRE ? 1 : T->nElem ? l[entier(ALEA, 0, T->nElem - 1)] : 0; phase(P, TI_JOUE, 0); if (P->j[i].bot) botPlusTard(P, i, 2200 + (int)(hasard(ALEA) * 3300), 0);
}
static void ticBombe(Partie *P) { if (T->tour >= modeOption(P)) { gagnants(P, true); return; } T->tour++; T->meche = 25000 + (uint32_t)(hasard(ALEA) * 20000); T->boum = P->t + T->meche; T->chaleur = 0; T->glisse = 0; T->seul = -1; tacheDonne(P, entier(ALEA, 0, P->n - 1)); }
static void ticJuge(Partie *P, int i, bool ok) { if (ok) { T->adv = i; T->glisse = 0; tacheDonne(P, (i + 1) % P->n); } else { T->glisse = P->t; T->boum = T->boum > P->t + 5200 ? T->boum - 4000 : P->t + 1200; tacheDonne(P, i); } }
static void ticJoue(Partie *P, int i, int v) { if (T->phase == TI_JOUE && i == T->aQui) ticJuge(P, i, tacheOk(T, v)); }
static void ticTick(Partie *P) {
	if (T->phase == TI_BOUM) { if (P->t >= T->fin) ticBombe(P); return; } int i = T->aQui; uint32_t r = reste(T->boum, P->t); T->chaleur = r < T->meche * .25f ? 2 : r < T->meche * .55f ? 1 : 0;
	if (!r) { P->j[i].score++; T->seul = i; T->aQui = -1; T->glisse = 0; phase(P, TI_BOUM, 3500); return; } if (P->j[i].bot && P->t >= T->botA[i]) ticJuge(P, i, hasard(ALEA) >= ((float[3]){.35f, .2f, .08f})[P->niveau]);
}

// ───────────── Aiguillage ─────────────
void tableDebut(Partie *P) {
	memset(T, 0, sizeof *T); memset(&P->x, 0, sizeof P->x); P->tricheur = -1; P->perdu = false; T->aQui = -1; T->refusDe = -1; T->segment = -1; T->tire = -1; memset(T->choix, -1, sizeof T->choix); memset(P->gagnant, 0, sizeof P->gagnant); memset(P->gain, 0, sizeof P->gain); TOUS(i) { P->j[i].vies = 0; P->participe[i] = true; } P->nHum = 0; TOUS(i) if (!P->j[i].bot) P->humains[P->nHum++] = i;
	if (MODEX[P->mode].debut) { MODEX[P->mode].debut(P); return; }
	switch (P->mode) {
		case MO_LIBRE: libreChoix(P); break; case MO_BATAILLE: { uint8_t l[MAXJ]; TOUS(i) l[i] = i; melange(ALEA, l, P->n); TOUS(i) T->equipe[l[i]] = i & 1; batailleSuite(P); break; }
		case MO_SOLO: TOUS(i) if (!P->j[i].bot) P->j[i].vies = 3; memset(T->choix, 0, sizeof T->choix); soloSuite(P); break; case MO_DEFIS: T->valeur = modeOption(P); TOUS(i) if (!P->j[i].bot) P->j[i].vies = T->valeur; defisSuite(P); break;
		case MO_ROUE: TOUS(i) P->j[i].score = 500; T->valeur = 500; roueTour(P); break; case MO_PAIRES: pairesDebut(P); break; case MO_LOTO: lotoDebut(P); break; case MO_QUIZ: for (int i = 0; i < 30; i++) T->questions[i] = i; melange(ALEA, T->questions, 30); quizTour(P); break; case MO_PLATEAU: plateauDebut(P); break; default: ticBombe(P);
	}
}
void tableResultat(Partie *P) { if (MODEX[P->mode].tick) { if (MODEX[P->mode].resultat) MODEX[P->mode].resultat(P); return; } switch (P->mode) { case MO_LIBRE: libreResultat(P); break; case MO_BATAILLE: batailleResultat(P); break; case MO_SOLO: soloResultat(P); break; case MO_DEFIS: defisResultat(P); break; case MO_ROUE: roueResultat(P); break; case MO_PAIRES: TOUS(i) if (P->place[i] == 0) { P->gain[i] = 1; T->bonus[i]++; } break; case MO_LOTO: lotoResultat(P); break; case MO_PLATEAU: plateauResultat(P); break; default: break; } }
void tableSuite(Partie *P) {
	TOUS(i) P->participe[i] = true; memset(T->botA, 0, sizeof T->botA);
	if (MODEX[P->mode].tick) { if (MODEX[P->mode].suite) MODEX[P->mode].suite(P); return; }
	switch (P->mode) { case MO_LIBRE: libreChoix(P); break; case MO_BATAILLE: T->tour++; batailleSuite(P); break; case MO_SOLO: soloSuite(P); break; case MO_DEFIS: defisSuite(P); break; case MO_ROUE: if (T->finale) gagnants(P, false); else roueSuivant(P); break; case MO_PAIRES: pairesBouge(P); T->vedette = 0; pairesTour(P); break; case MO_LOTO: lotoSuite(P); break; case MO_PLATEAU: plateauSuite(P); break; default: break; }
}
void tableTick(Partie *P) {
	if (MODEX[P->mode].tick) { MODEX[P->mode].tick(P); return; } bool f = T->fin && P->t >= T->fin;
	switch (P->mode) {
		case MO_LIBRE: if (f) libreJoue(P, T->aQui, -1); break; case MO_BATAILLE: case MO_DEFIS: if (f) partieMini(P, tousMasque(P), -1); break; case MO_SOLO: if (f) { uint32_t q = 0; TOUS(i) q |= (uint32_t)(P->j[i].bot || enCourse(P, i)) << i; memset(T->choix, 0, sizeof T->choix); partieMini(P, q, -1); } break;
		case MO_ROUE: roueTick(P); break; case MO_PAIRES: pairesTick(P); break; case MO_LOTO: lotoTick(P); break; case MO_QUIZ: quizTick(P); break; case MO_TICTAC: ticTick(P); break; case MO_PLATEAU: plateauTick(P); break; default: break;
	}
}
void tableJoue(Partie *P, int i, int v) {
	if (P->etape != ET_TABLE || i < 0 || i >= P->n) return;
	if (v == PASSER) { if (modePassable(P)) T->fin = P->t ? P->t : 1; return; }
	if (T->secret) { if (i == T->aQui) { T->secret = false; T->pas++; } return; } if (MODEX[P->mode].joue) { MODEX[P->mode].joue(P, i, v); return; }
	switch (P->mode) { case MO_LIBRE: libreJoue(P, i, v); break; case MO_ROUE: roueJoue(P, i, v); break; case MO_PAIRES: pairesJoue(P, i, v); break; case MO_LOTO: lotoJoue(P, i, v); break; case MO_QUIZ: quizJoue(P, i, v); break; case MO_TICTAC: ticJoue(P, i, v); break; case MO_PLATEAU: plateauJoue(P, i, v); break; default: break; }
}
