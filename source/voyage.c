// Mode « Tour du monde » : règles de packages/server/src/game/modes/voyage.ts, carte de shared/src/globe.ts (donnees.c).
#include "outilsmodes.h"
#define V (&P->x.vo)
const InfoCarte CARTES_T[6] = {{"Train", 5, "Avance du nombre indiqué"}, {"Taxi", 10, "Avance de 1, 2 ou 3 cases"}, {"Hélico", 10, "Avance de 8 cases"}, {"Avion", 10, "Vers l'aéroport de ton choix"}, {"Montgolfière", 5, "Une roue choisit de 3 à 8 cases"}, {"Super voyage", 20, "Va droit à une destination à la une"}};
enum { SU_SUIVANT, SU_ARRIVE, SU_SEUL, SU_POSE, SU_CASES, SU_BOULOT };
void nomCarte(CarteT c, char *b, int n) { if (c.genre == CT_TRAIN) snprintf(b, n, "Train %d", c.v); else snprintf(b, n, "%s", CARTES_T[c.genre % 6].nom); }
int globeDist(int a, int b) { static uint8_t d[NB_GLOBE][NB_GLOBE]; static bool pret; if (!pret) { memset(d, 99, sizeof d); for (int s = 0; s < NB_GLOBE; s++) { uint8_t f[NB_GLOBE]; int n = 1, k = 0; f[0] = s; d[s][s] = 0; while (k < n) { int c = f[k++]; for (int q = 0; q < GLOBE[c].nv; q++) { int v = GLOBE[c].v[q]; if (d[s][v] == 99) { d[s][v] = d[s][c] + 1; f[n++] = v; } } } } pret = true; } return d[a][b]; }
static int trouves; static void explore(int de, int c, int pas, uint8_t *ch, int n, uint8_t opt[], uint8_t chemins[][8], uint8_t nCh[]) {
	if (n == pas) { for (int k = 0; k < trouves; k++) if (opt[k] == c) return; opt[trouves] = c; memcpy(chemins[trouves], ch, 8); nCh[trouves++] = n; return; }
	for (int q = 0; q < GLOBE[c].nv; q++) { int v = GLOBE[c].v[q]; bool vu = v == de; for (int k = 0; k < n; k++) vu |= ch[k] == v; if (vu) continue; ch[n] = v; explore(de, v, pas, ch, n + 1, opt, chemins, nCh); }
}
int globeVoisins(int de, int pas, uint8_t opt[], uint8_t chemins[][8], uint8_t nCh[]) { for (; pas > 0; pas--) { uint8_t ch[8] = {0}; trouves = 0; explore(de, de, pas, ch, 0, opt, chemins, nCh); if (trouves) return trouves; } return 0; }
static int pieces(Partie *P, int i, int n) { int a = V->pieces[i]; V->pieces[i] = a + n < 0 ? 0 : a + n; return V->pieces[i] - a; }
static CarteT carteHasard(Partie *P) { float r = hasard(ALEA); if (r < .4f) return (CarteT){CT_TRAIN, 4 + entier(ALEA, 0, 2)}; return (CarteT){r < .55f ? CT_TAXI : r < .7f ? CT_MONTGOL : r < .82f ? CT_HELICO : r < .95f ? CT_AVION : CT_SUPER, 8}; }
static bool donne(Partie *P, int i, CarteT c) { if (V->nMain[i] >= 4) return false; V->main[i][V->nMain[i]++] = c; return true; }
static CarteT enleve(Partie *P, int i, int k) { CarteT c = V->main[i][k]; for (V->nMain[i]--; k < V->nMain[i]; k++) V->main[i][k] = V->main[i][k + 1]; return c; }
static uint8_t valeurRangee(Partie *P) { static const uint8_t R[10] = {1, 1, 2, 2, 3, 3, 4, 4, 5, 6}; return R[entier(ALEA, 0, 9)]; }
static void ala_une(Partie *P) {                        // un nouveau voyage à thème : trois destinations, trois photos
	uint8_t l[NB_GLOBE]; int n = 0; for (int c = 0; c < NB_GLOBE; c++) if (GLOBE[c].genre == GK_DEST) { bool pris = false; TOUS(i) pris |= V->pos[i] == c; if (!pris) l[n++] = c; } melange(ALEA, l, n); V->nUne = n < 3 ? n : 3;
	for (int k = 0; k < V->nUne; k++) { int d = GLOBE[l[k]].dest, f[3], m = 0; for (int p = 0; p < 3; p++) if (!V->prises[d * 3 + p]) f[m++] = p; V->une[k].c = l[k]; V->une[k].photo = m ? f[entier(ALEA, 0, m - 1)] : entier(ALEA, 0, 2); }
}
static void finVoyage(Partie *P) { int m = -1; TOUS(i) { int s = V->nPhotos[i] * 10000 + V->pieces[i]; if (s > m) m = s; } TOUS(i) P->gagnant[i] = V->nPhotos[i] * 10000 + V->pieces[i] == m; partiePodium(P); }
static void tour(Partie *P) { T->tour++; int n = modeOption(P); if (T->tour > n && ++V->prol > (n < 10 ? n : 10)) { finVoyage(P); return; } T->vedette = T->aQui = -1; T->texte[0] = 0; V->but = 1; partieMini(P, tousMasque(P), -1); }
void voyageDebut(Partie *P) { TOUS(i) { V->pieces[i] = 10; V->ordre[i] = i; } for (int k = 0; k < 5; k++) V->rangee[k] = valeurRangee(P); ala_une(P); T->vedette = -1; phase(P, VO_INTRO, 3500); }
static void demande(Partie *P, int ph) { int i = T->aQui = T->vedette; phase(P, ph, delai(P, i, ph == VO_CARTE ? 30000 : 20000, 1300)); }
static void suivant(Partie *P) { if (V->finit) { finVoyage(P); return; } if (++V->rang >= P->n) { tour(P); return; } T->vedette = V->ordre[V->rang]; T->texte[0] = 0; V->nChemin = 0; V->photo = -1; V->fente = -1; V->roue = 0; demande(P, VO_CARTE); }
static void montre(Partie *P, int suite) { T->aQui = -1; V->suite = suite; phase(P, VO_DIT, 2600); }
static int presUne(const Partie *P, int c) { int m = NB_GLOBE; for (int k = 0; k < V->nUne; k++) { int d = globeDist(c, V->une[k].c); if (d < m) m = d; } return m; }
static int listeDe(int genre, int sauf, uint8_t *l) { int n = 0; for (int c = 0; c < NB_GLOBE; c++) if (GLOBE[c].genre == genre && c != sauf) l[n++] = c; return n; }
static void choisitCase(Partie *P, int pas) { V->pas = pas; V->nOpt = globeVoisins(V->pos[T->vedette], pas, V->opt, V->chemins, V->nCh); DIRE("choisit sa case d'arrivée (%d case%s).", pas, pas > 1 ? "s" : ""); demande(P, VO_CASE); }
static bool achetePhoto(Partie *P, int i, int c) {
	int k = 0; while (k < V->nUne && V->une[k].c != c) k++; if (k == V->nUne || V->pieces[i] < 10) return false; int p = GLOBE[c].dest * 3 + V->une[k].photo; pieces(P, i, -10); if (V->nPhotos[i] < 24) V->photos[i][V->nPhotos[i]] = p; V->nPhotos[i]++; P->j[i].score = V->nPhotos[i]; V->prises[p] = 1; V->photo = p; for (V->nUne--; k < V->nUne; k++) V->une[k] = V->une[k + 1]; if (!V->nUne) ala_une(P); if (V->prol) V->finit = true; return true;
}
static void saute(Partie *P, int c) { int i = T->vedette; V->pos[i] = c; V->chemin[0] = c; V->nChemin = 1; V->tours++; }
static void teleporte(Partie *P, int c) { saute(P, c); DIRE("Super voyage : direction %s !", DESTINATIONS[GLOBE[c].dest].nom); achetePhoto(P, T->vedette, c); montre(P, SU_ARRIVE); }
static void joueCarte(Partie *P, int k, int pas) {
	int i = T->vedette; CarteT c = enleve(P, i, k); V->frais = 0; switch (c.genre) {
		case CT_TRAIN: case CT_HELICO: snprintf(V->dit, sizeof V->dit, c.genre == CT_TRAIN ? "prend le train : %d cases." : "prend l'hélico : %d cases.", c.v); choisitCase(P, c.v); break; case CT_TAXI: snprintf(V->dit, sizeof V->dit, "prend un taxi : %d case%s.", pas, pas > 1 ? "s" : ""); choisitCase(P, pas); break;
		case CT_MONTGOL: V->roue = 3 + entier(ALEA, 0, 5); snprintf(V->dit, sizeof V->dit, "vole en montgolfière : %d cases !", V->roue); DIRE("monte en montgolfière : la roue tourne..."); V->suite = SU_CASES; T->aQui = -1; phase(P, VO_ROUE, 2400); break;
		case CT_AVION: DIRE("prend l'avion : vers quel aéroport ?"); V->nOpt = listeDe(GK_AEROPORT, V->pos[i], V->opt); demande(P, VO_AVION); break; default: DIRE("utilise un Super voyage : quelle destination ?"); V->nOpt = V->nUne; for (int q = 0; q < V->nUne; q++) V->opt[q] = V->une[q].c; demande(P, VO_SUPER); }
}
static void retourne(Partie *P, int f) { int v = V->rangee[f]; V->rangee[f] = valeurRangee(P); V->fente = f; T->valeur = v; snprintf(V->dit, sizeof V->dit, "avance de %d case%s.", v, v > 1 ? "s" : ""); DIRE("retourne une carte : %d case%s !", v, v > 1 ? "s" : ""); T->aQui = -1; phase(P, VO_REVELE, 1500); }
static void surprise(Partie *P, char *b, int n) {
	int i = T->vedette, o = (i + entier(ALEA, 1, P->n - 1)) % P->n, k; do k = entier(ALEA, 0, 7); while (k == 2 && T->tour < 7); char c[24];
	switch (k) {
		case 0: { int g = -pieces(P, o, -5); pieces(P, i, g); snprintf(b, n, "Surprise « Collecte » : %s lui donne %d pièce%s.", P->j[o].nom, g, g > 1 ? "s" : ""); break; } case 1: { int g = 0; TOUS(q) if (q != i) g -= pieces(P, q, -entier(ALEA, 1, 6)); pieces(P, i, g); snprintf(b, n, "Surprise « Cadeaux » : les autres lui offrent %d pièces !", g); break; }
		case 2: { int g = 0; TOUS(q) g += V->pieces[q]; TOUS(q) V->pieces[q] = g / P->n; snprintf(b, n, "Surprise « Partage » : tout le monde a maintenant %d pièces !", g / P->n); break; }
		case 3: { int l[MAXJ], m = 0; TOUS(q) if (q != i && V->nMain[q]) l[m++] = q; if (!m || V->nMain[i] >= 4) { snprintf(b, n, "Surprise « Voleur » : rien à voler..."); break; } o = l[entier(ALEA, 0, m - 1)]; CarteT q = enleve(P, o, entier(ALEA, 0, V->nMain[o] - 1)); donne(P, i, q); nomCarte(q, c, 24); snprintf(b, n, "Surprise « Voleur » : il prend une carte %s à %s !", c, P->j[o].nom); break; }
		case 4: { int a = V->pos[i], z = V->pos[o]; saute(P, z); V->pos[o] = a; snprintf(b, n, "Surprise « Tornade » : il échange sa place avec %s !", P->j[o].nom); break; } case 5: saute(P, entier(ALEA, 0, NB_GLOBE - 1)); snprintf(b, n, "Surprise « OVNI » : le voilà à l'autre bout du monde !"); break;
		case 6: { CarteT q = carteHasard(P); nomCarte(q, c, 24); if (donne(P, i, q)) snprintf(b, n, "Surprise « Billet gratuit » : une carte %s.", c); else snprintf(b, n, "Surprise « Billet gratuit »... mais sa main est pleine !"); break; } default: { int g = -pieces(P, i, -5); snprintf(b, n, "Surprise « Valise perdue » : il perd %d pièce%s.", g, g > 1 ? "s" : ""); }
	}
}
static void arrive(Partie *P, bool rien) {               // l'effet de la case où l'on s'arrête
	int i = T->vedette, c = V->pos[i]; char pre[96] = "", b[140] = "", n[24]; if (V->photo >= 0) snprintf(pre, sizeof pre, "Photo-souvenir : %s ! ", DESTINATIONS[V->photo / 3].photos[V->photo % 3]); int s = SU_SUIVANT;
	if (rien) snprintf(b, sizeof b, V->photo >= 0 ? "" : "arrive à destination."); else switch (GLOBE[c].genre) {
		case GK_DEPART: { CarteT q = carteHasard(P); nomCarte(q, n, 24); if (donne(P, i, q)) snprintf(b, sizeof b, "passe à Paris et reçoit une carte %s.", n); else snprintf(b, sizeof b, "est à Paris, mais sa main est pleine."); break; } case GK_GARE: { CarteT q = {CT_TRAIN, 4 + entier(ALEA, 0, 2)}; if (donne(P, i, q)) snprintf(b, sizeof b, "reçoit une carte Train %d à la gare.", q.v); else snprintf(b, sizeof b, "est à la gare, mais sa main est pleine."); break; }
		case GK_BOULOT: V->roue = entier(ALEA, 1, 10); V->suite = SU_BOULOT; DIRE("fait un petit boulot : la roue tourne..."); T->aQui = -1; phase(P, VO_ROUE, 2400); return; case GK_BOUTIQUE: for (int k = 0; k < 3; k++) V->offre[k] = carteHasard(P); DIRE("entre dans une boutique."); demande(P, VO_BOUTIQUE); return;
		case GK_AEROPORT: case GK_PORT: { bool a = GLOBE[c].genre == GK_AEROPORT; if (V->pieces[i] < 5) { snprintf(b, sizeof b, a ? "est à l'aéroport, mais n'a pas 5 pièces pour partir." : "est au port, mais n'a pas 5 pièces pour partir."); break; } DIRE(a ? "est à l'aéroport : s'envoler pour 5 pièces ?" : "est au port : traverser pour 5 pièces ?"); V->frais = 5; V->nOpt = listeDe(GLOBE[c].genre, c, V->opt); demande(P, a ? VO_AVION : VO_BATEAU); return; }
		case GK_SURPRISE: surprise(P, b, sizeof b); break; case GK_SEUL: snprintf(b, sizeof b, "joue seul contre tous ! Victoire : 15 pièces. Défaite : 5 pour chaque autre."); s = SU_SEUL; break; default: snprintf(b, sizeof b, V->photo >= 0 ? "" : "visite la destination."); }
	DIRE("%s%s", pre, b); montre(P, s);
}
static void bouge(Partie *P, int c) { int k = 0, i = T->vedette; while (k < V->nOpt && V->opt[k] != c) k++; if (k == V->nOpt) return; V->nChemin = V->nCh[k]; memcpy(V->chemin, V->chemins[k], 8); V->tours++; V->pos[i] = c; DIRE("%s", V->dit); achetePhoto(P, i, c); T->aQui = -1; phase(P, VO_BOUGE, V->nChemin * 320 + 300); }
static void voyage(Partie *P, int c) { bool a = T->phase == VO_AVION; if (c == 99) { DIRE(a ? "reste à l'aéroport." : "reste au port."); montre(P, SU_SUIVANT); return; } bool ok = false; for (int k = 0; k < V->nOpt; k++) ok |= V->opt[k] == c; if (!ok) return; pieces(P, T->vedette, -V->frais); saute(P, c); DIRE(a ? "s'envole vers un autre aéroport !" : "traverse l'océan !"); montre(P, SU_POSE); }
static void achete(Partie *P, int k) { int i = T->vedette; char n[24]; if (k == 99) DIRE("ressort de la boutique sans rien acheter."); else { CarteT c = V->offre[k]; int p = CARTES_T[c.genre].prix; nomCarte(c, n, 24); if (V->pieces[i] < p) DIRE("n'a pas assez de pièces pour cette carte."); else if (!donne(P, i, c)) DIRE("a déjà la main pleine."); else { pieces(P, i, -p); DIRE("achète une carte %s pour %d pièces.", n, p); } } montre(P, SU_SUIVANT); }
static float valeurCase(const Partie *P, int i, int c) { int p = V->pieces[i], g = GLOBE[c].genre; if (p >= 10) for (int k = 0; k < V->nUne; k++) if (V->une[k].c == c) return 100; return 40 - presUne(P, c) + (g == GK_BOULOT || g == GK_GARE ? 3 : g == GK_SURPRISE ? 1 : g == GK_BOUTIQUE && p >= 15 ? 2 : g == GK_AEROPORT && p >= 5 ? 2 : 0); }
static int plusPres(const Partie *P, const uint8_t *l, int n) { int b = l[0]; for (int k = 1; k < n; k++) if (presUne(P, l[k]) < presUne(P, b)) b = l[k]; return b; }
static float mieux(const Partie *P, int i, int pas) { uint8_t o[NB_GLOBE], c[NB_GLOBE][8], n[NB_GLOBE]; int m = globeVoisins(V->pos[i], pas, o, c, n); float b = -1e9f; for (int k = 0; k < m; k++) b = fmaxf(b, valeurCase(P, i, o[k])); return b; }
static void decide(Partie *P) {                          // bot, ou joueur qui n'a pas choisi à temps
	int i = T->vedette, p = V->pieces[i]; switch (T->phase) {
		case VO_CARTE: { float b = -1e9f; int bk = 0, bp = 1; for (int k = 0; k < V->nMain[i]; k++) { CarteT c = V->main[i][k]; float s = -1e9f; int pa = 1; if (c.genre == CT_TRAIN || c.genre == CT_HELICO) s = mieux(P, i, c.v); else if (c.genre == CT_TAXI) { for (int n = 1; n < 4; n++) { float v = mieux(P, i, n); if (v > s) { s = v; pa = n; } } } else if (c.genre == CT_AVION) { uint8_t l[NB_GLOBE]; int n = listeDe(GK_AEROPORT, -1, l); s = 38 - presUne(P, plusPres(P, l, n)); } else if (c.genre == CT_SUPER) s = p >= 10 ? 120 : -1e9f; if (s > b) { b = s; bk = k; bp = pa; } } if (b >= 100) joueCarte(P, bk, bp); else retourne(P, entier(ALEA, 0, 4)); break; }
		case VO_CASE: { int b = V->opt[0]; float s = -1e9f; for (int k = 0; k < V->nOpt; k++) { float v = valeurCase(P, i, V->opt[k]) + hasard(ALEA) * .5f; if (v > s) { s = v; b = V->opt[k]; } } bouge(P, b); break; }
		case VO_AVION: case VO_BATEAU: { int c = plusPres(P, V->opt, V->nOpt); if (!V->frais) { voyage(P, c); break; } bool vaut = P->j[i].bot && p >= V->frais && presUne(P, c) + 4 < presUne(P, V->pos[i]) && (p - V->frais >= 10 || p < 10); voyage(P, vaut ? c : 99); break; }
		case VO_BOUTIQUE: { static const uint8_t R[6] = {2, 4, 1, 3, 5, 0}; int b = -1; if (P->j[i].bot && V->nMain[i] < 4) for (int k = 0; k < 3; k++) if (CARTES_T[V->offre[k].genre].prix <= p - (p >= 15 ? 10 : 0) && (b < 0 || R[V->offre[k].genre] < R[V->offre[b].genre])) b = k; achete(P, b >= 0 && (V->nMain[i] < 2 || V->offre[b].genre == CT_SUPER) ? b : 99); break; }
		case VO_SUPER: teleporte(P, plusPres(P, V->opt, V->nOpt)); break; }
}
void voyageJoue(Partie *P, int i, int v) {               // carte : 0 à 4 dans la rangée, 10 + 4 × n° + pas dans sa main ; case, port ou aéroport : son numéro ; 99 : non
	if (i != T->aQui || v < 0) return; switch (T->phase) {
		case VO_CARTE: if (v < 5) retourne(P, v); else if (v >= 10) { int k = (v - 10) / 4, pa = (v - 10) % 4; if (k >= V->nMain[i] || (V->main[i][k].genre == CT_TAXI && !pa) || (V->main[i][k].genre == CT_SUPER && V->pieces[i] < 10)) return; joueCarte(P, k, pa); } break; case VO_CASE: bouge(P, v); break; case VO_AVION: case VO_BATEAU: voyage(P, v); break; case VO_BOUTIQUE: if (v < 3 || v == 99) achete(P, v); break;
		case VO_SUPER: for (int k = 0; k < V->nOpt; k++) if (V->opt[k] == v) { teleporte(P, v); break; } break; default: break; }
}
void voyageTick(Partie *P) {
	if (!T->fin || P->t < T->fin) return; int i = T->vedette; switch (T->phase) {
		case VO_INTRO: tour(P); break; case VO_CARTE: case VO_CASE: case VO_AVION: case VO_BATEAU: case VO_BOUTIQUE: case VO_SUPER: decide(P); break; case VO_REVELE: choisitCase(P, T->valeur); break; case VO_BOUGE: arrive(P, false); break;
		case VO_ROUE: if (V->suite == SU_CASES) choisitCase(P, V->roue); else { pieces(P, i, V->roue); DIRE("gagne %d pièce%s en petit boulot !", V->roue, V->roue > 1 ? "s" : ""); montre(P, SU_SUIVANT); } break;
		case VO_DIT: if (V->suite == SU_ARRIVE) { if (V->photo >= 0) arrive(P, true); else suivant(P); } else if (V->suite == SU_POSE) { DIRE(GLOBE[V->pos[i]].genre == GK_AEROPORT ? "atterrit." : "accoste."); montre(P, SU_SUIVANT); } else if (V->suite == SU_SEUL) { V->but = 2; V->seul = i; partieMini(P, tousMasque(P), -1); } else suivant(P); break; }
}
void voyageResultat(Partie *P) {
	static const uint8_t G[4] = {10, 5, 3, 1}; if (V->but == 1) { TOUS(i) { int d = devant(P, i); P->gain[i] = pieces(P, i, G[d < 3 ? d : 3]); } ordreDuMini(P, V->ordre); return; } int s = V->seul; if (seulGagne(P, s)) { P->gain[s] = pieces(P, s, 15); return; } float m = 0; TOUS(k) if (k != s) m += P->place[k]; if (P->place[s] > m / (P->n - 1)) TOUS(k) if (k != s) P->gain[k] = pieces(P, k, 5);
}
void voyageSuite(Partie *P) { if (V->but == 1) V->rang = -1; suivant(P); }
