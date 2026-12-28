// Mode « La Grande Kermesse » : règles de packages/server/src/game/modes/kermesse.ts et calculs de shared/src/kermesse.ts.
#include "outilsmodes.h"
#define KE (&P->x.ke)
const char *NIVEAUX_K[4] = {"Petit stand", "Stand décoré", "Grand stand", "Attraction vedette"};
enum { AF_FINI, AF_ENCHERE, AF_PERDU, AF_PERDU2, AF_RACHAT };
static int r5(float n) { return (int)floorf(n / 5 + .5f) * 5; }
int kPrixPlus(int c) { return r5(STANDS[c].prix * .5f); }
int kValeur(const EtatKermesse *k, int c) { return k->proprio[c] < 0 ? 0 : STANDS[c].prix + k->niveau[c] * kPrixPlus(c); }
bool kAllee(const EtatKermesse *k, int c, int i) { if (STANDS[c].genre != SK_STAND) return false; for (int q = 0; q < NB_STANDS; q++) if (STANDS[q].allee == STANDS[c].allee && k->proprio[q] != i) return false; return true; }
int kLoyer(const EtatKermesse *k, int c) { static const float F[4] = {.2f, .55f, 1, 1.6f}; int p = k->proprio[c]; if (p < 0) return 0; if (STANDS[c].genre == SK_TRAIN) { bool deux = true; for (int q = 0; q < NB_STANDS; q++) if (STANDS[q].genre == SK_TRAIN && k->proprio[q] != p) deux = false; return deux ? 100 : 40; } int b = r5(STANDS[c].prix * F[k->niveau[c] & 3]); return kAllee(k, c, p) ? r5(b * 1.5f) : b; }
int kFortune(const EtatKermesse *k, int i) { int s = k->caisse[i]; for (int c = 0; c < NB_STANDS; c++) if (k->proprio[c] == i) s += kValeur(k, c); return s; }
int kRachat(const EtatKermesse *k, int c) { return k->proprio[c] < 0 || STANDS[c].genre != SK_STAND || k->niveau[c] >= 3 ? 0 : kValeur(k, c) * 2; }
bool kPeutPlus(const EtatKermesse *k, int c, int i) { return k->proprio[c] == i && STANDS[c].genre == SK_STAND && k->niveau[c] < 3 && kPrixPlus(c) <= k->caisse[i] && kAllee(k, c, i); }
static void maj(Partie *P) { TOUS(i) P->j[i].score = kFortune(KE, i); }
static void ajoute(char *b, int n, const char *s) { int k = strlen(b), m = strlen(s); if (k + m < n) memcpy(b + k, s, m + 1); }
static void vole(Partie *P, int de, int a, int n) { KE->paieDe = de; KE->paieA = a; KE->paie = n; KE->paieNo++; }      // les tickets volent d'un joueur à l'autre ; 255 : la fontaine ou la kermesse
static void gagne(Partie *P, int i, int n, int de) { if (n <= 0) return; KE->caisse[i] += n; vole(P, de, i, n); }
static void paie(Partie *P, int i, int a, int n, char *b, int t) {      // a = 255 : à la fontaine. S'il manque des tickets, les stands les moins chers sont revendus à moitié prix
	if (b) b[0] = 0; int v = 0; while (KE->caisse[i] < n) { int m = -1; for (int c = 0; c < NB_STANDS; c++) if (KE->proprio[c] == i && (m < 0 || kValeur(KE, c) < kValeur(KE, m))) m = c; if (m < 0) break; KE->caisse[i] += kValeur(KE, m) / 2; KE->proprio[m] = -1; KE->niveau[m] = 0; if (b) { ajoute(b, t, v++ ? ", " : " Il a dû revendre : "); ajoute(b, t, STANDS[m].nom); } } if (v && b) ajoute(b, t, ".");
	int p = n < KE->caisse[i] ? n : KE->caisse[i]; KE->caisse[i] -= p; if (a != 255) KE->caisse[a] += p; else KE->pot += p; vole(P, i, a, p); if (p < n) { KE->caisse[i] = 200; if (b) snprintf(b, t, " Ruiné ! La kermesse lui offre 200 tickets pour repartir."); }
}
static int garde(Partie *P, int i) { return P->j[i].perso == AGRESSIF ? 40 : P->j[i].perso == PRECIS ? 220 : P->j[i].perso == GLITCH ? entier(ALEA, 0, 299) : 120; }
static void demande(Partie *P, int ph) { T->aQui = T->vedette; maj(P); phase(P, ph, delai(P, T->aQui, ph == KE_LANCE ? 30000 : 25000, 1000)); }
static void fini(Partie *P) { T->aQui = -1; maj(P); phase(P, KE_FINI, 450); }
static void effet(Partie *P, int apres) { T->aQui = -1; KE->apres = apres; maj(P); int n = strlen(T->texte); phase(P, KE_EFFET, 1900 + (n > 60 ? (n - 60) * 22 : 0)); }
static void suivant(Partie *P); static void enchere(Partie *P, int c);
static void tour(Partie *P) { if (T->tour >= modeOption(P)) { maj(P); gagnants(P, false); return; } if (T->tour && T->tour % 2 == 0 && KE->joue != T->tour) { KE->joue = T->tour; T->vedette = T->aQui = -1; KE->but = 1; partieMini(P, tousMasque(P), -1); return; } T->tour++; KE->rang = -1; suivant(P); }
void kermesseDebut(Partie *P) { memset(KE->proprio, -1, sizeof KE->proprio); memset(KE->perdu, -1, sizeof KE->perdu); remplit(KE->ordre, P->n); melange(ALEA, KE->ordre, P->n); TOUS(i) KE->caisse[i] = 800; T->vedette = -1; maj(P); phase(P, KE_INTRO, 3500); }
static void agrandit(Partie *P, int i, int c) { KE->caisse[i] -= kPrixPlus(c); KE->niveau[c]++; maj(P); T->rev++; }
static void debutTour(Partie *P, bool encore) { int i = T->vedette; KE->rejoue = false; KE->de[0] = KE->de[1] = 0; KE->c = -1; DIRE("%s", KE->perdu[i] >= 0 ? "est perdu dans le Labyrinthe des miroirs" : encore ? "a fait un double et rejoue !" : "va lancer les dés"); if (P->j[i].bot) { int g = garde(P, i) + 100; for (int k = 0; k < 3; k++) { int b = -1; for (int c = 0; c < NB_STANDS; c++) if (kPeutPlus(KE, c, i) && kPrixPlus(c) <= KE->caisse[i] - g && (b < 0 || kPrixPlus(c) > kPrixPlus(b))) b = c; if (b < 0) break; agrandit(P, i, b); } } demande(P, KE_LANCE); }
static void suivant(Partie *P) { KE->doubles = 0; if (++KE->rang >= P->n) { tour(P); return; } T->vedette = KE->ordre[KE->rang]; debutTour(P, false); }
static void perd(Partie *P, int i) { KE->pos[i] = KE->depart = 7; KE->perdu[i] = 0; KE->rejoue = false; }
static void lance(Partie *P) {
	int i = T->vedette, a = KE->de[0] = entier(ALEA, 1, 6), b = KE->de[1] = entier(ALEA, 1, 6), t = a + b; bool d = a == b; char x[120] = ""; T->aQui = -1; T->lances++; KE->reste = t; KE->sens = 1;
	if (KE->perdu[i] >= 0) { if (d) { KE->perdu[i] = -1; DIRE("fait un double et trouve la sortie du Labyrinthe !"); } else if (KE->perdu[i] >= 2) { KE->perdu[i] = -1; paie(P, i, 255, 50, x, sizeof x); DIRE("fait %d. 3 essais : on le raccompagne dehors contre 50 tickets.%s", t, x); } else { KE->perdu[i]++; KE->reste = 0; DIRE("fait %d, pas de double... il se cogne encore dans un miroir.", t); maj(P); phase(P, KE_DES, 1900); T->moteur = AF_FINI; return; } }
	else { KE->doubles = d ? KE->doubles + 1 : 0; KE->rejoue = d; DIRE("fait %d%s", t, d ? ", un double !" : ""); if (KE->doubles >= 3) { DIRE("fait un troisième double d'affilée... la tête qui tourne, direction le Labyrinthe !"); T->moteur = AF_PERDU; maj(P); phase(P, KE_DES, 1900); return; } }
	T->moteur = -1; maj(P); phase(P, KE_DES, 1400);
}
static void sort(Partie *P, bool plan) { int i = T->vedette; if (plan) { KE->plan[i] = 0; DIRE("sort son plan et quitte le Labyrinthe : aux dés !"); } else { paie(P, i, 255, 50, NULL, 0); DIRE("paie 50 tickets et sort du Labyrinthe : aux dés !"); } KE->perdu[i] = -1; demande(P, KE_LANCE); }
static void marche(Partie *P, int pas) { int i = T->vedette, s = pas < 0 ? -1 : 1, n = abs(pas); KE->sens = s; KE->depart = KE->pos[i]; for (int k = 0; k < n; k++) { KE->pos[i] = (KE->pos[i] + s + NB_STANDS) % NB_STANDS; if (s > 0 && !KE->pos[i]) gagne(P, i, 200, 255); } KE->reste = n; T->texte[0] = 0; T->aQui = -1; maj(P); phase(P, KE_BOUGE, n * 230 + 200); }
static void offre(Partie *P, int ph, int c, int prix) { KE->c = c; KE->prix = prix; if (ph == KE_ACHAT) DIRE("peut acheter « %s » pour %d tickets", STANDS[c].nom, prix); else if (ph == KE_AGRANDIT) DIRE("est chez lui et peut agrandir « %s » pour %d tickets", STANDS[c].nom, prix); else DIRE("peut racheter « %s » à %s pour %d tickets", STANDS[c].nom, P->j[KE->proprio[c]].nom, prix); demande(P, ph); }
static void carte(Partie *P) { if (!KE->nPaquet) { remplit(KE->paquet, NB_CARTES); melange(ALEA, KE->paquet, NB_CARTES); KE->nPaquet = NB_CARTES; } KE->carte = KE->paquet[--KE->nPaquet]; DIRE("ouvre une surprise..."); T->aQui = -1; phase(P, KE_CARTE, 3200); }
static void pose(Partie *P) {
	int i = T->vedette, c = KE->pos[i]; char x[120]; const CaseK *s = &STANDS[c]; switch (s->genre) {
		case SK_STAND: case SK_TRAIN: { int p = KE->proprio[c]; if (p < 0) { if (KE->caisse[i] < s->prix) { DIRE("n'a pas assez de tickets pour « %s » (%d).", s->nom, s->prix); KE->c = c; effet(P, AF_ENCHERE); } else offre(P, KE_ACHAT, c, s->prix); return; }
			if (p == i) { if (s->genre == SK_STAND && KE->niveau[c] < 3 && KE->caisse[i] >= kPrixPlus(c)) offre(P, KE_AGRANDIT, c, kPrixPlus(c)); else { DIRE("fait une pause chez lui, à « %s ».", s->nom); effet(P, AF_FINI); } return; }
			int l = kLoyer(KE, c); paie(P, i, p, l, x, sizeof x); DIRE("s'amuse à « %s » et paie %d tickets à %s.%s", s->nom, l, P->j[p].nom, x); KE->c = c; KE->gagnant = p; effet(P, AF_RACHAT); return; }
		case SK_SURPRISE: carte(P); return; case SK_DUEL: DIRE("choisit son adversaire : le gagnant prend 100 tickets au perdant"); demande(P, KE_DUEL); return; case SK_ENTREE: DIRE("s'arrête à l'Entrée et compte sa recette."); break; case SK_LABY: DIRE("visite le Labyrinthe des miroirs, sans se perdre."); break;
		case SK_FONTAINE: { int g = KE->pot; KE->pot = 0; if (!g) DIRE("fait un vœu à la fontaine... elle est vide pour l'instant."); else { gagne(P, i, g, 255); DIRE("fait un vœu et ramasse toute la fontaine : +%d tickets !", g); } break; } case SK_CLOWN: DIRE("suit le clown farceur... et se perd dans le Labyrinthe des miroirs !"); effet(P, AF_PERDU); return;
		default: { int d = (int)lroundf(KE->caisse[i] / 50.f) * 5; d = d < 10 ? 10 : d > 150 ? 150 : d; paie(P, i, 255, d, x, sizeof x); DIRE("participe au grand nettoyage : %d tickets pour la fontaine.%s", d, x); } } effet(P, AF_FINI);
}
static void appliqueCarte(Partie *P) {
	int i = T->vedette, n = 0; const CarteK *c = &CARTES_K[KE->carte]; char x[120] = ""; switch (c->effet) {
		case 0: if (c->v >= 0) { gagne(P, i, c->v, 255); DIRE("gagne %d tickets.", c->v); } else { paie(P, i, 255, -c->v, x, sizeof x); DIRE("verse %d tickets à la fontaine.%s", -c->v, x); } break;
		case 1: if (c->v >= 0) { TOUS(o) if (o != i) { int g = c->v < KE->caisse[o] ? c->v : KE->caisse[o]; KE->caisse[o] -= g; n += g; } gagne(P, i, n, 255); DIRE("reçoit %d tickets en cadeau.", n); } else { TOUS(o) if (o != i) { char y[120]; paie(P, i, o, -c->v, y, sizeof y); if (!x[0]) memcpy(x, y, sizeof x); } DIRE("offre %d tickets à chacun.%s", -c->v, x); } break;
		case 2: marche(P, (c->v - KE->pos[i] + NB_STANDS) % NB_STANDS); return; case 3: marche(P, c->v); return; case 4: perd(P, i); DIRE("se retrouve dans le Labyrinthe des miroirs."); break; case 5: KE->plan[i] = 1; DIRE("range le plan du Labyrinthe dans sa poche."); break;
		case 6: { int b = -1; for (int q = 0; q < NB_STANDS; q++) if (KE->proprio[q] == i && STANDS[q].genre == SK_STAND && KE->niveau[q] < 3 && (b < 0 || kPrixPlus(q) > kPrixPlus(b))) b = q; if (b < 0) { gagne(P, i, 60, 255); DIRE("n'a pas de stand à décorer : +60 tickets à la place."); } else { KE->niveau[b]++; DIRE("voit « %s » gagner un niveau !", STANDS[b].nom); } break; }
		default: for (int q = 0; q < NB_STANDS; q++) n += KE->proprio[q] == i; if (!n) DIRE("n'a aucun stand : rien à payer !"); else { paie(P, i, 255, -c->v * n, x, sizeof x); DIRE("paie %d tickets pour ses %d stand%s.%s", -c->v * n, n, n > 1 ? "s" : "", x); } } effet(P, AF_FINI);
}
static int dansAllee(const Partie *P, int i, int c, bool *rival) { *rival = false; if (STANDS[c].genre != SK_STAND) return 0; int n = 0, o[2] = {-1, -1}, k = 0; for (int q = 0; q < NB_STANDS; q++) if (q != c && STANDS[q].allee == STANDS[c].allee) { n += KE->proprio[q] == i; if (k < 2) o[k++] = KE->proprio[q]; } *rival = o[0] >= 0 && o[0] == o[1] && o[0] != i; return n; }
static bool veut(Partie *P, int i) { bool riv; int r = KE->caisse[i] - KE->prix, m = dansAllee(P, i, KE->c, &riv), g = garde(P, i); if (T->phase == KE_RACHAT) return r >= g + (m == 2 ? 0 : 400) && m >= 1; return r >= (m || riv ? g / 2 : g); }
static const char *nouvelle(const Partie *P, int i, int c) { return kAllee(KE, c, i) ? " Allée complète : les prix grimpent, et il peut l'agrandir !" : ""; }
static void repond(Partie *P, bool oui) {
	int i = T->vedette, c = KE->c, ph = T->phase; if (!oui) { if (ph == KE_ACHAT) enchere(P, c); else fini(P); return; } if (ph == KE_AGRANDIT) { agrandit(P, i, c); DIRE("agrandit « %s » : %s !", STANDS[c].nom, NIVEAUX_K[KE->niveau[c]]); }
	else if (ph == KE_RACHAT) { int o = KE->proprio[c]; paie(P, i, o, KE->prix, NULL, 0); KE->proprio[c] = i; DIRE("rachète « %s » à %s !%s", STANDS[c].nom, P->j[o].nom, nouvelle(P, i, c)); } else { KE->caisse[i] -= KE->prix; KE->proprio[c] = i; KE->niveau[c] = 0; vole(P, i, 255, KE->prix); DIRE("achète « %s » !%s", STANDS[c].nom, nouvelle(P, i, c)); } effet(P, AF_FINI);
}
// Enchère secrète : chacun fait une seule offre, la plus haute l'emporte et paie son offre
static uint32_t misesFaites(const Partie *P) { uint32_t m = 0; TOUS(i) m |= (uint32_t)(KE->mise[i] >= 0) << i; return m; }
static void encore(Partie *P) { if (partage(P)) { TOUS(k) if (!P->j[k].bot && KE->mise[k] < 0) { demandeA(P, k); return; } T->aQui = -1; T->pas++; TOUS(k) if (KE->mise[k] < 0 && T->botA[k]) T->botA[k] = P->t; } }
static void enchere(Partie *P, int c) {
	int m = r5(STANDS[c].prix * .5f), n = 0; if (m < 5) m = 5; TOUS(i) { bool ok = KE->caisse[i] >= m; n += ok; KE->mise[i] = ok ? -1 : 0; } if (!n || P->n < 2) { fini(P); return; } KE->c = c; KE->min = m; DIRE("laisse « %s » : enchère secrète pour tout le monde !", STANDS[c].nom); T->aQui = -1; bool h = false; memset(T->botA, 0, sizeof T->botA); TOUS(i) if (KE->mise[i] < 0) { if (P->j[i].bot) botPlusTard(P, i, 900 + hasard(ALEA) * 1800, 0); else h = true; }
	phase(P, KE_ENCHERE, P->reseau ? 18000 : h ? 0 : 3500); if (h) encore(P);
}
static void mise(Partie *P, int i, int v) { if (KE->mise[i] >= 0 || v < 0 || (v && v < KE->min) || v > KE->caisse[i]) return; KE->mise[i] = v; T->rev++; if (i == T->aQui) encore(P); if (misesFaites(P) == tousMasque(P)) T->fin = P->t + 500; }
static void adjuge(Partie *P) { int m = 0, l[MAXJ], n = 0; TOUS(i) if (KE->mise[i] > m) m = KE->mise[i]; if (m >= KE->min) TOUS(i) if (KE->mise[i] == m) l[n++] = i; KE->gagnant = n ? l[entier(ALEA, 0, n - 1)] : -1; KE->prix = n ? m : 0; if (n) { KE->caisse[KE->gagnant] -= m; KE->proprio[KE->c] = KE->gagnant; KE->niveau[KE->c] = 0; vole(P, KE->gagnant, 255, m); } T->texte[0] = 0; T->aQui = -1; maj(P); phase(P, KE_ADJUGE, 2800); }
void kermesseJoue(Partie *P, int i, int v) {             // dés : 0 ; sortir en payant : 1, avec le plan : 2 ; 100 + case : agrandir. Offre : 1 oui, 0 non. Duel : l'adversaire. Enchère : la mise
	if (T->phase == KE_ENCHERE) { mise(P, i, v); return; } if (i != T->aQui) return; switch (T->phase) {
		case KE_LANCE: if (v >= 100 && v < 100 + NB_STANDS) { if (kPeutPlus(KE, v - 100, i)) agrandit(P, i, v - 100); } else if (v == 2 && KE->plan[i] && KE->perdu[i] >= 0) sort(P, true); else if (v == 1 && KE->perdu[i] >= 0 && KE->caisse[i] >= 50) sort(P, false); else if (v < 0 && P->j[i].bot && KE->perdu[i] >= 0 && KE->plan[i]) sort(P, true); else if (v < 0 && P->j[i].bot && KE->perdu[i] >= 0 && KE->caisse[i] > 350) sort(P, false); else if (v <= 0) lance(P); break;
		case KE_ACHAT: case KE_AGRANDIT: case KE_RACHAT: if (v < 0) v = P->j[i].bot && veut(P, i); repond(P, v == 1); break; case KE_DUEL: if (v < 0) TOUS(k) if (k != i && (v < 0 || KE->caisse[k] > KE->caisse[v])) v = k; if (v < 0 || v >= P->n || v == i) return; T->adv = v; T->aQui = -1; KE->but = 2; partieMini(P, 1u << i | 1u << v, -1); break; default: break; }
}
void kermesseTick(Partie *P) {
	if (T->phase == KE_ENCHERE) TOUS(i) if (aBot(P, i)) { bool riv; int c = KE->c, m = dansAllee(P, i, c, &riv); float e = .5f + hasard(ALEA) * .5f + m * .25f + (riv ? .2f : 0), a = fminf(STANDS[c].prix * e, KE->caisse[i] - garde(P, i) / 2.f); int v = (int)floorf(a / 5) * 5; mise(P, i, v >= KE->min ? v : 0); }
	if (!T->fin || P->t < T->fin) return; int i = T->vedette; switch (T->phase) {
		case KE_INTRO: tour(P); break; case KE_LANCE: case KE_ACHAT: case KE_AGRANDIT: case KE_RACHAT: case KE_DUEL: kermesseJoue(P, T->aQui, -1); break; case KE_DES: if (T->moteur == AF_FINI) fini(P); else if (T->moteur == AF_PERDU) { perd(P, i); T->texte[0] = 0; T->moteur = AF_FINI; maj(P); phase(P, KE_DES, 1900); } else marche(P, KE->reste); break;
		case KE_BOUGE: pose(P); break; case KE_CARTE: appliqueCarte(P); break; case KE_ENCHERE: adjuge(P); break; case KE_ADJUGE: fini(P); break;
		case KE_EFFET: if (KE->apres == AF_ENCHERE) enchere(P, KE->c); else if (KE->apres == AF_PERDU) { perd(P, i); T->texte[0] = 0; T->moteur = AF_FINI; phase(P, KE_DES, 1200); } else if (KE->apres == AF_RACHAT) { int p = kRachat(KE, KE->c); if (p && KE->proprio[KE->c] == KE->gagnant && KE->caisse[i] >= p) offre(P, KE_RACHAT, KE->c, p); else fini(P); } else fini(P); break;
		default: if (KE->rejoue && KE->perdu[i] < 0) debutTour(P, true); else suivant(P); }
}
void kermesseResultat(Partie *P) { if (KE->but == 1) { static const uint8_t G[4] = {120, 70, 40, 20}; TOUS(i) { int d = devant(P, i); P->gain[i] = d < 4 ? G[d] : 10; KE->caisse[i] += P->gain[i]; } } else { int i = T->vedette, a = T->adv; KE->gagnant = P->place[i] < P->place[a] ? i : P->place[a] < P->place[i] ? a : -1; if (KE->gagnant >= 0) { int l = KE->gagnant == i ? a : i, m = KE->caisse[l] < 100 ? KE->caisse[l] : 100; P->gain[KE->gagnant] = m; P->gain[l] = -m; KE->prix = m; KE->caisse[l] -= m; KE->caisse[KE->gagnant] += m; vole(P, l, KE->gagnant, m); } } maj(P); }
void kermesseSuite(Partie *P) { if (KE->but == 1) { tour(P); return; } int i = T->vedette, g = KE->gagnant; if (g < 0) DIRE("fait match nul au duel : personne ne paie."); else if (g == i) DIRE("gagne son duel et prend %d tickets à %s !", KE->prix, P->j[T->adv].nom); else DIRE("perd son duel : %d tickets pour %s.", KE->prix, P->j[g].nom); effet(P, AF_FINI); }
