// Mode « Plateau » : règles de packages/server/src/game/modes/plateau.ts et plateau tiré comme dans shared/src/board.ts (équipes et plateau personnalisé compris).
#include "outilsmodes.h"
#define L (&P->pl)
#define ECART 1.7f
#define RANGEE 4.4f
const Objet OBJETS[5] = {{"", 0, ""}, {"Dé pipé", 12, "Tu choisis ton dé, de 1 à 6."}, {"Dé à 12 faces", 8, "Remplace ton dé pour un lancer."}, {"Aimant à pièces", 10, "Attire les pièces des autres... ou l'inverse !"}, {"Brouilleur", 6, "Cache les infos de tous, 2 tours."}};
enum { AP_JOUEUR, AP_AVANCE, AP_POSE, AP_POSE2, AP_PLUS, AP_MOINS, AP_BOUTIQUE, AP_ECHANGE, AP_DUEL, AP_DEFI, AP_REDESCEND, AP_FIN };

// ───────────── Équipes et règles ─────────────
const char *EQUIPES[4] = {"Rouge", "Bleue", "Verte", "Jaune"}; const uint32_t COUL_EQUIPE[4] = {0xF0483E, 0x2F7BEF, 0x2DB866, 0xF2B705};
static bool equipes(const Partie *P) { return P->mode == MO_PLATEAU && P->equipes >= 2; }
bool memeEquipe(const Partie *P, int a, int b) { return a == b || (equipes(P) && T->equipe[a] == T->equipe[b]); }
static bool porte(const Partie *P, int i) { if (!equipes(P)) return true; if (T->vedette >= 0 && memeEquipe(P, i, T->vedette)) return i == T->vedette; for (int k = 0; k < i; k++) if (T->equipe[k] == T->equipe[i]) return false; return true; }      // un seul porte-monnaie par équipe
static void pieces(Partie *P, int i, int n) { int a = P->j[i].score + n; if (a < 0) a = 0; TOUS(k) if (memeEquipe(P, k, i)) P->j[k].score = a; }
static const char *nomPorte(const Partie *P, int i, char *b) { if (!equipes(P)) return P->j[i].nom; sprintf(b, "l'équipe %s", EQUIPES[T->equipe[i] & 3]); return b; }
void plateauPerso(ReglesPlateau *r) { *r = (ReglesPlateau){false, 3, 4, 4, 0, 1, 10, 2, 1, 0, true, true, true, true, 45, {40, 20, 16, 7, 8, 3, 3, 3}}; }
int plateauLongueur(const Partie *P) { return P->rp.perso ? P->rp.cases : modeOption(P); }
static ReglesPlateau regles(const Partie *P) { if (P->rp.perso) return P->rp; ReglesPlateau r; plateauPerso(&r); static const uint8_t W[8] = {44, 22, 18, 7, 0, 3, 3, 3}; memcpy(r.poids, W, 8); int d = (int)lroundf(modeOption(P) / 18.f); r.detours = d < 3 ? 3 : d > 5 ? 5 : d; return r; }
static int rangEquipes(const Partie *P, int *rg) {      // classe les équipes d'après la place moyenne de leurs joueurs ; renvoie le dernier rang
	float m[4]; int n[4] = {0}, b[4]; for (int e = 0; e < 4; e++) { m[e] = 0; b[e] = 99; rg[e] = 99; } TOUS(i) { int e = T->equipe[i] & 3, d = devant(P, i); m[e] += d; n[e]++; if (d < b[e]) b[e] = d; } for (int e = 0; e < 4; e++) if (n[e]) m[e] = m[e] / n[e] * 100 + b[e]; int der = 0;
	for (int e = 0; e < 4; e++) if (n[e]) { int k = 0; for (int f = 0; f < 4; f++) if (n[f] && m[f] < m[e] - .001f) { bool vu = false; for (int g = 0; g < f; g++) vu |= n[g] && fabsf(m[g] - m[f]) < .001f; k += !vu; } rg[e] = k; if (k > der) der = k; } return der;
}

// ───────────── Le plateau ─────────────
static int tire(uint32_t *g, const uint8_t *w) { int t = 0; for (int i = 0; i < 8; i++) t += w[i]; if (!t) return CA_VIDE; int r = entier(g, 0, t - 1); for (int i = 0; i < 8; i++) { r -= w[i]; if (r < 0) return i; } return CA_VIDE; }
static void distances(Plateau *l) { memset(l->dist, 0xFF, sizeof l->dist); l->dist[l->fin] = 0; for (bool ch = true; ch;) { ch = false; for (int i = 0; i < l->nc; i++) for (int k = 0; k < l->c[i].nb; k++) if (l->dist[l->c[i].suiv[k]] + 1 < l->dist[i]) { l->dist[i] = l->dist[l->c[i].suiv[k]] + 1; ch = true; } } }
void plateauCompte(Plateau *l) { distances(l); }
static void plateauTire(Partie *P, int total) { const ReglesPlateau rp = regles(P);
	Plateau *l = L; memset(l, 0, sizeof *l); int parRangee = total <= 45 ? 8 : 10, r = 0, col = 0, tourne = 0, rg[CASES] = {0}, cl[CASES] = {0}; l->nc = total; l->fin = total - 1; l->graine = P->alea;
	for (int i = 0; i < total; i++) { bool gd = !(r & 1); float x, z; if (tourne) { x = (gd ? parRangee - 1 : 0) * ECART + (gd ? .9f : -.9f); z = r * RANGEE + (tourne == 2 ? RANGEE / 3 : 2 * RANGEE / 3); rg[i] = r; cl[i] = -1; if (!--tourne) { r++; col = 0; } } else { x = (gd ? col : parRangee - 1 - col) * ECART; z = r * RANGEE; rg[i] = r; cl[i] = col; if (++col == parRangee) tourne = 2; } l->c[i] = (CaseP){CA_VIDE, {i + 1, 0}, i + 1 < total, 0, (int16_t)(x * 100), (int16_t)(z * 100)}; }
	int der = rg[total - 1], veut = rp.detours > 6 ? 6 : rp.detours, pris[6][3], np = 0;
	for (int e = 0; e < 400 && l->nf < veut; e++) {
		int ra = entier(ALEA, 0, der), sp = entier(ALEA, 3, 5), a0 = entier(ALEA, 1, parRangee - 2 - sp), at = -1, re = -1; for (int i = 0; i < total; i++) if (rg[i] == ra) { if (cl[i] == a0) at = i; if (cl[i] == a0 + sp) re = i; }
		if (l->nc > CASES - 10) break; if (at < 1 || re < 0 || re >= l->fin || at + 1 > l->fin - 2) continue; bool non = false; for (int f = 0; f < l->nf; f++) non |= l->fo[f][0] == at || l->fo[f][2] == at || l->fo[f][0] == re; if (non) continue;
		int pa = ra & 1 ? parRangee - 1 - a0 : a0, pb = ra & 1 ? parRangee - 1 - a0 - sp : a0 + sp, lo = pa < pb ? pa : pb, hi = pa < pb ? pb : pa, g = -1; for (int k = 0, d = entier(ALEA, 0, 1); k < 2 && g < 0; k++) { int q = (k ^ d) ? ra - 1 : ra; bool libre = q >= 0 && q < der; for (int z = 0; z < np; z++) if (pris[z][0] == q && !(pris[z][2] + 1 < lo || pris[z][1] - 1 > hi)) libre = false; if (libre) g = q; }
		if (g < 0) continue; pris[np][0] = g; pris[np][1] = lo; pris[np++][2] = hi; int s = g == ra ? 1 : -1; float ax = l->c[at].x / 100.f, az = l->c[at].z / 100.f, bx = l->c[re].x / 100.f, le[101], px = ax, pz = az; le[0] = 0;
		for (int i = 1; i <= 100; i++) { float t = i / 100.f, x = ax + (bx - ax) * t, z = az + s * sinf(3.14159265f * t) * RANGEE * .55f; le[i] = le[i - 1] + hypotf(x - px, z - pz); px = x; pz = z; }
		int nb = (int)(le[100] / 1.15f) - 1; if (nb > sp + 3) nb = sp + 3; if (nb < sp + 1) nb = sp + 1; int prem = l->nc; for (int k = 1; k <= nb; k++) { int i = 0; while (i < 100 && le[i] < le[100] * k / (nb + 1)) i++; float t = i / 100.f; l->c[l->nc] = (CaseP){CA_VIDE, {k < nb ? l->nc + 1 : re, 0}, 1, 1, (int16_t)((ax + (bx - ax) * t) * 100), (int16_t)((az + s * sinf(3.14159265f * t) * RANGEE * .55f) * 100)}; l->nc++; }
		l->c[at].suiv[1] = prem; l->c[at].nb = 2; uint8_t f[5] = {at, prem, re, re - at, nb + 1}; memcpy(l->fo[l->nf++], f, 5);
	}
	const uint8_t *PRINC = rp.poids; static const uint8_t DET[8] = {25, 38, 15, 22, 0, 0, 0, 0}; int av[CASES]; memset(av, -1, sizeof av); for (int i = 0; i < l->nc; i++) for (int k = 0; k < l->c[i].nb; k++) { int s = l->c[i].suiv[k]; if (av[s] < 0 || l->c[s].det) av[s] = i; }
	for (int i = 0; i < l->nc; i++) { CaseP *c = &l->c[i]; if (!i) { c->type = CA_DEPART; continue; } if (i == l->fin) { c->type = CA_ARRIVEE; continue; } if (!c->det && (i <= 2 || i >= l->fin - 1)) continue; uint8_t w[8]; memcpy(w, c->det ? DET : PRINC, 8); int t1 = av[i] < 0 ? -1 : l->c[av[i]].type, t2 = av[i] < 0 || av[av[i]] < 0 ? -1 : l->c[av[av[i]]].type; if (rp.varie) { if (t1 > 0 && t1 < 8) w[t1] = 0; if (!t1 && !t2) w[0] = 0; } if (c->det && !l->c[c->suiv[0]].det && l->c[c->suiv[0]].type && l->c[c->suiv[0]].type < 8) w[l->c[c->suiv[0]].type] = 0; if (!c->det && i <= 4) w[CA_MALUS] = 0; c->type = tire(ALEA, w); }
	int bt = (int)lroundf(total / 15.f); if (bt < 2) bt = 2; if (rp.perso) bt = 0; for (int k = 1; k <= bt; k++) { int id = (int)lroundf((float)total * k / (bt + 1)); for (; id < l->fin - 2; id++) { bool f = false; for (int q = 0; q < l->nf; q++) f |= l->fo[q][0] == id || l->fo[q][2] == id; if (!f) break; } if (id > 3 && id < l->fin - 2) l->c[id].type = CA_BOUTIQUE; }
	distances(l);
}

// ───────────── Le tour d'un joueur ─────────────
static void suivant(Partie *P); static void tour(Partie *P);
static void dit(Partie *P, int type, int apres, uint32_t dure) { L->effet = type; T->moteur = apres; phase(P, PL_EFFET, dure); }
static void vaCase(Plateau *l, int i, int c) { l->pos[i] = c; if (l->nTrace[i] < TRACE) l->trace[i][l->nTrace[i]++] = c; else { memmove(l->trace[i], l->trace[i] + 1, TRACE - 1); l->trace[i][TRACE - 1] = c; } if (l->nChemin < CHEMIN) l->chemin[l->nChemin++] = c; }
static bool bouge(Partie *P, int apres) { T->moteur = apres; if (!L->nChemin) return false; phase(P, PL_BOUGE, L->nChemin * 330 + 250); return true; }
static void apres(Partie *P);
static void enRoute(Partie *P, int ap) { if (!bouge(P, ap)) apres(P); }
static bool achete(const Partie *P, int i) { int n = 0, m = regles(P).objets; for (int k = 0; k < 4; k++) n += L->obj[i][k] > 0; return n < (m > 4 ? 4 : m) && P->j[i].score >= 6; }
static void avance(Partie *P) {
	int i = T->vedette; L->nChemin = 0; bool bout = false;
	while (L->reste > 0 && L->pos[i] != L->fin) { CaseP *c = &L->c[L->pos[i]]; if (c->nb > 1) { if (L->nChemin) break; T->aQui = i; phase(P, PL_CHOIX, delai(P, i, 20000, 1300)); return; } vaCase(L, i, c->suiv[0]); L->reste--; if (L->c[L->pos[i]].type == CA_BOUTIQUE && L->vue != L->pos[i] && achete(P, i)) { bout = true; break; } }
	enRoute(P, bout ? AP_BOUTIQUE : L->reste > 0 ? AP_AVANCE : AP_POSE);
}
static void plus(Partie *P, int n) { int i = T->vedette; L->nChemin = 0; for (; n > 0 && L->pos[i] != L->fin; n--) vaCase(L, i, L->c[L->pos[i]].suiv[0]); enRoute(P, AP_POSE2); }
static void recule(Plateau *l, int i, int n, bool chemin) { for (; n > 0 && l->nTrace[i] > 1; n--) { l->nTrace[i]--; l->pos[i] = l->trace[i][l->nTrace[i] - 1]; if (chemin && l->nChemin < CHEMIN) l->chemin[l->nChemin++] = l->pos[i]; } }
static void moins(Partie *P, int n, int ap) { L->nChemin = 0; recule(L, T->vedette, n, true); enRoute(P, ap); }
static void evenement(Partie *P) {
	switch (entier(ALEA, 0, 4)) {
		case 0: { int g = 5 * regles(P).fois; TOUS(i) if (porte(P, i)) pieces(P, i, g); DIRE(equipes(P) ? "Pluie de pièces ! Chaque équipe gagne %d pièces." : "Pluie de pièces ! Tout le monde gagne %d pièces.", g); break; } case 1: TOUS(i) recule(L, i, 3, false); DIRE("Tremblement de terre ! Tout le monde recule de 3 cases."); break;
		case 2: TOUS(i) for (int k = 0; k < 3; k++) { int s = L->c[L->pos[i]].suiv[0]; if (L->pos[i] == L->fin || s == L->fin) break; int n = L->nChemin; vaCase(L, i, s); L->nChemin = n; } DIRE("Vent arrière ! Tout le monde avance de 3 cases."); break;
		case 3: { int t = 0, n = 0; TOUS(i) if (porte(P, i)) { t += P->j[i].score; n++; } int p = t / n, r = t - p * n; TOUS(i) if (porte(P, i)) pieces(P, i, p + (r-- > 0) - P->j[i].score); DIRE(equipes(P) ? "Redistribution ! Les pièces sont partagées : %d par équipe." : "Redistribution ! Les pièces sont partagées : %d chacun.", p); break; }
		default: { int a = -1, b = -1; char x[40], y[40]; TOUS(i) if (porte(P, i)) { if (a < 0 || P->j[i].score > P->j[a].score) a = i; if (b < 0 || P->j[i].score <= P->j[b].score) b = i; } if (a == b) TOUS(i) if (i != a && porte(P, i)) b = i; int t = 10 * regles(P).fois; if (P->j[a].score < t) t = P->j[a].score; pieces(P, a, -t); pieces(P, b, t); DIRE("Impôt solidaire ! %s donne %d pièces à %s.", nomPorte(P, a, x), t, nomPorte(P, b, y)); }
	}
}
static void pose(Partie *P, bool chaine) {
	int i = T->vedette, ty = L->c[L->pos[i]].type; L->grise = -1; const ReglesPlateau rp = regles(P); L->compte = ty == CA_MALUS ? rp.recul : rp.avance;
	if (chaine) { if (ty != CA_VIDE && ty != CA_BOUTIQUE && ty < 8) { DIRE("Pas d'effet en chaîne : la case ne s'active pas."); L->grise = L->pos[i]; dit(P, ty, AP_JOUEUR, 2200); } else { T->texte[0] = 0; dit(P, 0, AP_JOUEUR, 600); } return; }
	switch (ty) {
		case CA_BONUS: DIRE("Bonus ! +%d case%s.", rp.avance, rp.avance > 1 ? "s" : ""); dit(P, ty, AP_PLUS, 2200); break; case CA_MALUS: DIRE("Malus ! -%d case%s.", rp.recul, rp.recul > 1 ? "s" : ""); dit(P, ty, AP_MOINS, 2200); break; case CA_PIEGE: L->saute[i] = 1; DIRE("Piège ! Il passera son prochain tour."); dit(P, ty, AP_JOUEUR, 2200); break;
		case CA_DUEL: T->texte[0] = 0; T->aQui = i; phase(P, PL_DUEL, delai(P, i, 20000, 1300)); break; case CA_EVENEMENT: evenement(P); dit(P, ty, AP_JOUEUR, 2600); break;
		case CA_OVNI: { float r = hasard(ALEA); int n = 3 + entier(ALEA, 0, 7), m = 5 + entier(ALEA, 0, 10); L->compte = n; if (r < .3f) { DIRE("Un OVNI l'emporte : +%d cases !", n); dit(P, ty, AP_PLUS, 2200); } else if (r < .5f) { DIRE("Un OVNI le dépose en arrière : -%d cases !", n); dit(P, ty, AP_MOINS, 2200); } else if (r < .7f) { T->adv = (i + 1 + entier(ALEA, 0, P->n - 2)) % P->n; DIRE("L'OVNI échange sa place avec %s !", P->j[T->adv].nom); dit(P, ty, AP_ECHANGE, 2200); }
			else if (r < .85f) { pieces(P, i, m); DIRE("L'OVNI laisse un cadeau : +%d pièces !", m); dit(P, ty, AP_JOUEUR, 2200); } else { if (m > P->j[i].score) m = P->j[i].score; pieces(P, i, -m); DIRE("L'OVNI aspire %d pièce%s !", m, m > 1 ? "s" : ""); dit(P, ty, AP_JOUEUR, 2200); } break; }
		default: T->texte[0] = 0; dit(P, 0, AP_JOUEUR, 600);
	}
}
static void sommet(Partie *P) { bool autres = false; TOUS(k) autres |= !memeEquipe(P, k, T->vedette); if (!regles(P).final || !autres) { if (equipes(P)) DIRE("Arrivée ! Victoire de l'équipe %s !", EQUIPES[T->equipe[T->vedette] & 3]); else DIRE("Arrivée ! Victoire !"); dit(P, CA_ARRIVEE, AP_FIN, 2800); return; } DIRE("Au sommet ! Défi final : gagner le mini-jeu seul contre tous."); dit(P, CA_ARRIVEE, AP_DEFI, 2800); }
static void apres(Partie *P) {
	int i = T->vedette; if (T->phase == PL_BOUGE && L->pos[i] == L->fin) { sommet(P); return; }
	switch (T->moteur) {
		case AP_AVANCE: avance(P); break; case AP_POSE: pose(P, false); break; case AP_POSE2: pose(P, true); break; case AP_PLUS: plus(P, L->compte); break; case AP_MOINS: moins(P, L->compte, AP_POSE2); break; case AP_REDESCEND: moins(P, 6, AP_JOUEUR); break;
		case AP_BOUTIQUE: L->vue = L->pos[i]; T->aQui = i; phase(P, PL_BOUTIQUE, delai(P, i, 25000, 2000)); break;
		case AP_ECHANGE: { int a = T->adv; uint8_t p = L->pos[i], tr[TRACE]; int n = L->nTrace[i]; L->pos[i] = L->pos[a]; L->pos[a] = p; memcpy(tr, L->trace[i], TRACE); memcpy(L->trace[i], L->trace[a], TRACE); memcpy(L->trace[a], tr, TRACE); L->nTrace[i] = L->nTrace[a]; L->nTrace[a] = n; L->chemin[0] = L->pos[i]; L->nChemin = 1; bouge(P, AP_POSE2); break; }
		case AP_DUEL: L->but = 2; partieMini(P, 1u << i | 1u << T->adv, -1); break; case AP_DEFI: { uint32_t q = 1u << i; TOUS(k) if (!memeEquipe(P, k, i)) q |= 1u << k; L->but = 3; partieMini(P, q, -1); break; } case AP_FIN: TOUS(k) P->gagnant[k] = memeEquipe(P, k, i); partiePodium(P); break; default: suivant(P);
	}
}
static void tour(Partie *P) { T->tour++; L->rang = -1; T->aQui = -1; T->vedette = -1; T->texte[0] = 0; L->nDes = 0; phase(P, PL_TOUR, 2200); }
static void suivant(Partie *P) {
	if (++L->rang >= P->n) { const ReglesPlateau rp = regles(P); T->aQui = -1; if (rp.limite && T->tour >= rp.limite) { int b = 0; TOUS(k) { int d = L->dist[L->pos[k]] - L->dist[L->pos[b]]; if (d < 0 || (!d && P->j[k].score > P->j[b].score)) b = k; } TOUS(k) P->gagnant[k] = memeEquipe(P, k, b) || (L->dist[L->pos[k]] == L->dist[L->pos[b]] && P->j[k].score == P->j[b].score); partiePodium(P); return; }
		if (rp.chaque > 1 && T->tour % rp.chaque) { tour(P); return; } L->but = 1; partieMini(P, (1u << P->n) - 1, -1); return; } int i = T->vedette = L->ordre[L->rang]; T->aQui = i; L->vue = 255; L->utilise = 0; L->pipe = 0; L->grise = -1; L->nChemin = 0; T->texte[0] = 0; L->nDes = 0;
	if (L->saute[i]) { L->saute[i] = 0; DIRE("passe son tour (piège)."); dit(P, CA_PIEGE, AP_JOUEUR, 2200); return; }
	L->face[0] = 6; L->genre[0] = 0; L->nDes = 1; L->val[0] = L->val[1] = L->val[2] = 0; if (L->bonus[i]) { L->face[1] = L->bonus[i]; L->genre[1] = 1; L->nDes = 2; } phase(P, PL_LANCE, delai(P, i, 30000, 1300));
}
static void lance(Partie *P) { int i = T->vedette; for (int k = 0; k < L->nDes; k++) L->sort[k] = !k && L->pipe ? L->pipe : entier(ALEA, 1, L->face[k]); L->bonus[i] = 0; T->texte[0] = 0; T->aQui = -1; phase(P, PL_ROULE, 1600); }
static void utilise(Partie *P, int i, int o, int v) {
	int k = 3; while (k >= 0 && L->obj[i][k] != o) k--; if (k < 0 || L->utilise || (o == 1 && (v < 1 || v > 6))) return; L->obj[i][k] = 0; L->utilise = o;
	if (o == 1) { L->pipe = v; DIRE("utilise le Dé pipé : le dé fera %d !", v); } else if (o == 2) { L->face[0] = 12; L->genre[0] = 2; DIRE("utilise le Dé à 12 faces !"); } else if (o == 4) { L->brouille = T->tour + 1; DIRE("utilise le Brouilleur : infos cachées pendant 2 tours !"); }
	else if (hasard(ALEA) < .75f) { int g = 0; TOUS(a) if (!memeEquipe(P, a, i) && porte(P, a)) { int p = 3 + entier(ALEA, 0, 7); if (p > P->j[a].score) p = P->j[a].score; pieces(P, a, -p); g += p; } pieces(P, i, g); DIRE("utilise l'Aimant et attire %d pièce%s !", g, g > 1 ? "s" : ""); }
	else { int p = entier(ALEA, 1, 5), l[MAXJ], n = 0; TOUS(a) if (!memeEquipe(P, a, i) && porte(P, a)) l[n++] = a; if (p > P->j[i].score) p = P->j[i].score; if (!n) p = 0; pieces(P, i, -p); for (int q = 0; q < p; q++) pieces(P, l[(q + i) % n], 1); DIRE("utilise l'Aimant... retour de flamme ! %d pièce%s perdue%s.", p, p > 1 ? "s" : "", p > 1 ? "s" : ""); }
	T->pas++;
}
static int meilleurDe(const Partie *P, int de, int *gain) { int b = 6; *gain = 6; for (int v = 1; v <= 6; v++) { int c = de; for (int k = 0; k < v && c != L->fin; k++) c = L->c[c].suiv[0]; int t = L->c[c].type, g = c == L->fin ? 100 : v + (t == CA_BONUS ? 4 : t == CA_MALUS || t == CA_PIEGE ? -4 : 0); if (g > *gain) { *gain = g; b = v; } } return b; }
static bool botObjet(Partie *P, int i) {
	int d = L->dist[L->pos[i]], au = 0; TOUS(a) if (!memeEquipe(P, a, i) && porte(P, a)) au += P->j[a].score;
	for (int k = 0; k < 4; k++) { int o = L->obj[i][k], g; if (o == 1) { int v = meilleurDe(P, L->pos[i], &g); if (g >= 3 || d <= 6) { utilise(P, i, 1, v); return true; } } if ((o == 2 && d > 9) || (o == 3 && au >= 8) || (o == 4 && hasard(ALEA) < .3f)) { utilise(P, i, o, 0); return true; } } return false;
}
static void quitteBoutique(Partie *P) { T->aQui = -1; if (L->reste > 0) avance(P); else pose(P, false); }
static void prend(Partie *P, int i, int o) { if (o < 1 || o > 4 || P->j[i].score < OBJETS[o].prix) return; if (!achete(P, i)) return; int k = 0; while (L->obj[i][k]) k++; L->obj[i][k] = o; pieces(P, i, -OBJETS[o].prix); }
void plateauJoue(Partie *P, int i, int v) {
	if (i != T->aQui || i < 0) return;
	switch (T->phase) {
		case PL_LANCE: if (v < 0) { if (P->j[i].bot && !L->utilise && botObjet(P, i)) { T->fin = P->t + 1800; return; } lance(P); } else if (!v) lance(P); else if (v > 20) utilise(P, i, 1, v - 20); else if (v < 5 && v != 1) utilise(P, i, v, 0); break;
		case PL_CHOIX: { CaseP *c = &L->c[L->pos[i]]; if (v < 0) { int a = c->suiv[0], b = c->suiv[1]; v = hasard(ALEA) < (P->j[i].perso == AGRESSIF ? .45f : .1f) ? b : hasard(ALEA) > talent(P, i).adresse ? c->suiv[entier(ALEA, 0, 1)] : L->dist[a] <= L->dist[b] ? a : b; } if (v != c->suiv[0] && v != c->suiv[1]) return; T->aQui = -1; L->nChemin = 0; vaCase(L, i, v); L->reste--; enRoute(P, L->reste > 0 ? AP_AVANCE : AP_POSE); break; }
		case PL_BOUTIQUE: if (v < 0) { if (P->j[i].bot) for (int k = 0; k < (P->j[i].perso == AGRESSIF ? 2 : 1); k++) { int l[4], n = 0; for (int o = 1; o < 5; o++) if (OBJETS[o].prix <= P->j[i].score) l[n++] = o; if (n) prend(P, i, l[entier(ALEA, 0, n - 1)]); } quitteBoutique(P); } else if (!v) quitteBoutique(P); else { prend(P, i, v); T->pas++; if (!achete(P, i)) quitteBoutique(P); } break;
		case PL_DUEL: if (v < 0) { v = -1; TOUS(k) if (!memeEquipe(P, k, i) && (v < 0 || P->j[k].score > P->j[v].score)) v = k; } if (v < 0 || v >= P->n || memeEquipe(P, v, i)) return; T->adv = v; T->aQui = -1; DIRE("défie %s en duel ! Mise : %d pièces.", P->j[v].nom, regles(P).mise); dit(P, CA_DUEL, AP_DUEL, 2200); break;
	}
}
void plateauTick(Partie *P) {
	if (!T->fin || P->t < T->fin) return;
	switch (T->phase) {
		case PL_TOUR: suivant(P); break; case PL_LANCE: case PL_CHOIX: case PL_BOUTIQUE: case PL_DUEL: plateauJoue(P, T->aQui, -1); break;
		case PL_ROULE: memcpy(L->val, L->sort, sizeof L->val); if (L->nDes == 2 && L->val[0] == L->val[1] && regles(P).doubles) { DIRE("fait un double %d ! Un 3e dé est lancé.", L->val[0]); L->face[2] = 6; L->genre[2] = 3; L->sort[2] = entier(ALEA, 1, 6); L->nDes = 3; phase(P, PL_ROULE, 1600); L->val[2] = 0; break; } L->reste = 0; for (int k = 0; k < L->nDes; k++) L->reste += L->val[k]; L->total = L->reste; phase(P, PL_TOTAL, 900); break;
		case PL_TOTAL: T->texte[0] = 0; avance(P); break; default: apres(P);
	}
}
void plateauDebut(Partie *P) { plateauTire(P, plateauLongueur(P)); if (P->equipes >= 2) { uint8_t l[MAXJ]; remplit(l, P->n); melange(ALEA, l, P->n); int e = P->equipes < P->n ? P->equipes : P->n; TOUS(i) T->equipe[l[i]] = i % e; } TOUS(i) { P->j[i].score = P->rp.perso ? P->rp.pieces : 0; L->pos[i] = 0; L->trace[i][0] = 0; L->nTrace[i] = 1; L->ordre[i] = i; } L->but = 0; T->tour = 0; T->vedette = -1; partieMini(P, (1u << P->n) - 1, -1); }
static void range(Partie *P, bool tirage) { uint8_t av[MAXJ], o[MAXJ]; int n = 0; memcpy(av, L->ordre, sizeof av); if (tirage) for (int i = P->n - 1; i > 0; i--) { int k = entier(ALEA, 0, i); uint8_t t = av[i]; av[i] = av[k]; av[k] = t; } for (int pl = 0; pl < MAXJ; pl++) for (int k = 0; k < P->n; k++) if (P->place[av[k]] == pl) o[n++] = av[k]; if (n == P->n) memcpy(L->ordre, o, sizeof o); if (equipes(P)) { int rg[4], d = rangEquipes(P, rg); n = 0; memcpy(av, L->ordre, sizeof av); for (int e = 0; e <= d; e++) for (int k = 0; k < P->n; k++) if (rg[T->equipe[av[k]] & 3] == e) L->ordre[n++] = av[k]; } }
void plateauResultat(Partie *P) {
	int i = T->vedette, der = 0; TOUS(k) if (P->participe[k] && P->place[k] > der) der = P->place[k];
	if (L->but == 0) range(P, true);
	else if (L->but == 1) { range(P, false); static const uint8_t G[3] = {20, 10, 5}, D[3] = {6, 3, 2}; const ReglesPlateau rp = regles(P); int rg[4]; if (equipes(P)) der = rangEquipes(P, rg); TOUS(k) { int p = equipes(P) ? rg[T->equipe[k] & 3] : P->place[k]; P->gain[k] = (p < 3 ? G[p] : p == der ? 1 : 3) * rp.fois; P->j[k].score += P->gain[k]; L->bonus[k] = rp.des && p < der && p < 3 ? D[p] : 0; } }
	else if (L->but == 2) { int a = T->adv; if (P->place[i] != P->place[a]) { int g = P->place[i] < P->place[a] ? i : a, p = g == i ? a : i, m = regles(P).mise; if (P->j[p].score < m) m = P->j[p].score; pieces(P, p, -m); pieces(P, g, m); P->gain[g] = m; P->gain[p] = -m; } }
	else L->defi = seulGagne(P, i);
}
void plateauSuite(Partie *P) {
	if (L->but <= 1) { tour(P); return; } if (L->but == 2) { suivant(P); return; }
	if (L->defi) { if (equipes(P)) DIRE("Arrivée ! Victoire de l'équipe %s !", EQUIPES[T->equipe[T->vedette] & 3]); else DIRE("Arrivée ! Victoire !"); dit(P, CA_ARRIVEE, AP_FIN, 2800); } else { DIRE("rate le défi final et redescend de 6 cases !"); dit(P, CA_MALUS, AP_REDESCEND, 2600); }
}
