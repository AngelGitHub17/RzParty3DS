// Mode « Île aux défis » : règles de packages/server/src/game/modes/ile.ts et de shared/src/ile.ts.
#include "outilsmodes.h"
#define L (&P->x.il)
const InfoIle CASES_ILE[NB_ID] = {{"Départ", "Tout le monde part d'ici.", 0xFFFFFF}, {"Case calme", "Rien ne se passe.", 0xF2E0B6}, {"+4", "Avance de 4 cases.", 0x2F7BEF}, {"+5", "Avance de 5 cases.", 0x2F7BEF}, {"+6", "Avance de 6 cases.", 0x2F7BEF}, {"-4", "Recule de 4 cases.", 0xF0483E}, {"Tornade", "Un autre recule de 4 à 6 cases.", 0x8E9AAF}, {"OVNI", "Échange ta place avec un autre.", 0x18BDBD},
	{"1 contre tous", "Gagne seul contre tous : +10.", 0x9257E8}, {"Duel", "+7 pour toi, -7 pour lui.", 0x2DB866}, {"Dino", "+10, ou -4 à -9...", 0x7BCB3A}, {"Statue bleue", "+16 à +18 cases !", 0x1E5BC6}, {"Statue rouge", "-18 cases !", 0xB3261E}, {"Éruption", "Les cases spéciales font reculer.", 0xFF8A1F}, {"Crâne", "Direction le volcan !", 0x3C3C46}};
enum { DF_LIANE, DF_DRAGON, DF_CAISSES, DF_VOLCAN, DF_BOULE, DF_FINAL };
const Defi DEFIS_ILE[6] = {{5, "Saut à la liane"}, {21, "Mur du dragon"}, {38, "Caisses ou tonneaux"}, {45, "Volcan ou pas"}, {55, "Boule à pointes"}, {71, "Défi final"}};
const uint8_t VOLCAN[10] = {0, 1, 0, 1, 2, 0, 0, 0, 0, 3};       // 1 : +4 ; 2 : le cri ; 3 : la sortie
enum { AP_FINI, AP_POSE, AP_DEFI, AP_SORTIE, AP_SEUL, AP_VOLCAN, AP_LIANE };
int ileDefi(int c) { for (int k = 0; k < 6; k++) if (DEFIS_ILE[k].apres == c) return k; return -1; }
static void genere(Partie *P) {
	static const uint8_t N[NB_ID] = {[ID_P4] = 5, [ID_P5] = 3, [ID_P6] = 2, [ID_M4] = 6, [ID_TORNADE] = 3, [ID_OVNI] = 3, [ID_SEUL] = 4, [ID_DUEL] = 4, [ID_DINO] = 3, [ID_BLEUE] = 1, [ID_ROUGE] = 1, [ID_ERUPTION] = 2, [ID_CRANE] = 2}, O[13] = {ID_BLEUE, ID_ROUGE, ID_CRANE, ID_ERUPTION, ID_P4, ID_P5, ID_P6, ID_M4, ID_TORNADE, ID_OVNI, ID_SEUL, ID_DUEL, ID_DINO};
	for (int e = 0; e < 300; e++) { uint8_t *c = L->c; memset(c, ID_VIDE, SOMMET); c[0] = ID_DEPART; bool ok = true; uint8_t o[13]; memcpy(o, O, 13); melange(ALEA, o + 3, 10);
		for (int q = 0; q < 13 && ok; q++) for (int k = 0; k < N[o[q]] && ok; k++) { int t = o[q]; uint8_t l[SOMMET]; int n = 0; for (int i = 3; i < 70; i++) if (c[i] == ID_VIDE && ileDefi(i) < 0 && c[i - 1] != t && c[i + 1] != t && !(t == ID_ROUGE && i < 24) && !(t == ID_BLEUE && i > 50) && !(t == ID_CRANE && (i < 15 || i > 64)) && !(t == ID_ERUPTION && i < 10)) l[n++] = i; if (!n) ok = false; else c[l[entier(ALEA, 0, n - 1)]] = t; }
		int s = 0; for (int i = 0; i < SOMMET; i++) { s = c[i] == ID_VIDE ? s + 1 : 0; if (s > 3) ok = false; } if (ok) return; }
}
static int borneAvance(const Partie *P, int c, int but) { for (; c < but; c++) { int g = ileDefi(c); if (g >= 0 && !(g == DF_DRAGON && L->dragon)) return c; } return but > 71 ? 71 : but; }
static void scores(Partie *P) { TOUS(i) P->j[i].score = L->pos[i]; }
static void tour(Partie *P) { L->eruption = 0; T->texte[0] = 0; T->vedette = T->aQui = -1; if (T->tour >= 60) { int m = 0; TOUS(i) if (L->pos[i] > m) m = L->pos[i]; TOUS(i) P->gagnant[i] = L->pos[i] == m && L->volcan[i] < 0; partiePodium(P); return; } T->tour++; L->but = 1; partieMini(P, tousMasque(P), -1); }
void ileDebut(Partie *P) { genere(P); TOUS(i) { L->volcan[i] = -1; L->pointe[i] = 5; L->ordre[i] = i; } T->vedette = -1; phase(P, IL_INTRO, 3000); }
static void demande(Partie *P, int ph) { T->aQui = T->vedette; phase(P, ph, delai(P, T->aQui, 20000, 1100)); }
static void suivant(Partie *P) {
	scores(P); if (++L->rang >= P->n) { tour(P); return; } int i = T->vedette = L->ordre[L->rang]; L->defi = -1; L->std = L->bon = L->plus = 0; L->bonMax = L->bonus[i]; L->ok = -1; L->de = 0; if (L->pos[i] == SOMMET) { L->defi = DF_FINAL; L->faut = 6; }
	DIRE("%s", L->pos[i] == SOMMET ? "est au sommet : il faut 6 ou plus avec ses dés pour briser la statue !" : L->volcan[i] >= 0 ? "est dans le volcan..." : "lance les dés"); demande(P, IL_LANCE);
}
static void fini(Partie *P) { scores(P); T->aQui = -1; phase(P, IL_FINI, 500); }
static void effet(Partie *P, int apres) { T->aQui = -1; L->apres = apres; scores(P); phase(P, IL_EFFET, 1900); }
static void lance(Partie *P) {
	int i = T->vedette, m = L->bonus[i]; L->std = entier(ALEA, 1, 6); L->bonMax = m; L->bon = m ? entier(ALEA, 1, m) : 0; L->plus = m && L->bon == L->std ? entier(ALEA, 1, 6) : 0; int t = T->valeur = L->std + L->bon + L->plus; T->aQui = -1; T->lances++;
	if (L->pos[i] == SOMMET) { L->ok = t >= 6; L->de = t; DIRE(L->ok ? "fait %d et brise la statue du sommet !" : "fait %d... pas assez, on retentera au prochain tour.", t); phase(P, IL_RESULTAT, 2500); return; }
	DIRE(L->plus ? "fait un double ! Un dé en plus : %d en tout" : "fait %d", t); phase(P, IL_DES, L->plus ? 2100 : 1500);
}
static void defi(Partie *P);
static void marche(Partie *P, int pas, bool franchit) {  // avance jusqu'au bout ou jusqu'au prochain défi fermé
	int i = T->vedette, n = 0; L->depart = L->pos[i]; if (franchit) { L->pos[i]++; pas--; n++; } while (pas > 0) { int g = ileDefi(L->pos[i]); if (g >= 0 && !(g == DF_DRAGON && L->dragon)) break; L->pos[i]++; pas--; n++; } L->reste = pas; L->defi = -1; T->texte[0] = 0; if (!n && pas > 0) { defi(P); return; } L->apres = pas > 0 ? AP_DEFI : AP_POSE; T->aQui = -1; scores(P); phase(P, IL_BOUGE, n * 300 + 200);
}
static void defi(Partie *P) {
	int i = T->vedette, g = L->defi = ileDefi(L->pos[i]); L->ok = -1; L->de = 0; if (g == DF_CAISSES) { L->faut = 0; DIRE("choisit son chemin sur la cascade : les caisses ou les tonneaux ?"); demande(P, IL_CHEMIN); return; }
	if (g == DF_FINAL) { L->pos[i] = SOMMET; L->depart = SOMMET; } L->faut = g == DF_DRAGON ? 4 : g == DF_VOLCAN ? 3 : g == DF_BOULE ? L->pointe[i] : g == DF_FINAL ? 6 : 0; if (g == DF_LIANE) DIRE("attrape la liane : le dé dit jusqu'où il saute !"); else if (g == DF_FINAL) DIRE("arrive au sommet ! Un 6 brise la statue et fait gagner !"); else DIRE("est devant « %s » : il faut %d ou plus !", DEFIS_ILE[g].nom, L->faut); demande(P, IL_DEFI);
}
static void resout(Partie *P) {
	int i = T->vedette, v = L->de; L->ok = v >= L->faut; switch (L->defi) {
		case DF_LIANE: L->ok = 1; DIRE("s'élance à la liane : saut de %d case%s !", v, v > 1 ? "s" : ""); break; case DF_DRAGON: DIRE(L->ok ? "fait %d et brise le mur du dragon ! Le passage est ouvert." : "fait %d... le dragon crache du feu : recule de 3 cases !", v); if (L->ok) L->dragon = true; break;
		case DF_VOLCAN: DIRE(L->ok ? "fait %d et passe à côté du volcan !" : "fait %d... et tombe dans le volcan !", v); break; case DF_FINAL: DIRE(L->ok ? "fait %d et brise la statue du sommet !" : "fait %d... pas de 6. Au prochain tour, il faudra 6 ou plus avec ses dés.", v); break;
		default: if (L->ok) DIRE("fait %d : la boule à pointes est évitée !", v); else { DIRE("fait %d (il fallait %d)... la boule dévale ! Tous ceux du passage reculent de 11 cases.", v, L->faut); if (L->pointe[i] > 2) L->pointe[i]--; } }
	phase(P, IL_RESULTAT, 2300);
}
static void apresDefi(Partie *P) {
	int i = T->vedette, g = L->defi; if (g == DF_FINAL) { if (L->ok) { TOUS(k) P->gagnant[k] = k == i; scores(P); partiePodium(P); } else fini(P); return; } if (g == DF_LIANE) { L->depart = L->pos[i]; L->pos[i] += L->de; if (L->pos[i] > 71) L->pos[i] = 71; L->apres = AP_POSE; L->defi = -1; scores(P); phase(P, IL_BOUGE, 700); return; }
	if (g == DF_CAISSES && !L->ok) { L->pos[i]++; fini(P); return; } if (L->ok) { marche(P, L->reste, true); return; } if (g == DF_DRAGON) L->pos[i] -= 3; if (g == DF_VOLCAN) L->volcan[i] = 0; if (g == DF_BOULE) TOUS(k) if (L->volcan[k] < 0 && L->pos[k] > 45 && L->pos[k] <= 55) L->pos[k] -= 11; fini(P);
}
static void sortie(Partie *P) { int i = T->vedette, c = VOLCAN[L->volcan[i]]; if (c < 2) { fini(P); return; } L->volcan[i] = -1; DIRE(c == 2 ? "pousse un grand cri et ressort du volcan, là où il était tombé !" : "voit la lumière et ressort du volcan, là où il était tombé !"); effet(P, AP_FINI); }
static void recule(Partie *P, int i, int n) { L->pos[i] = L->pos[i] > n ? L->pos[i] - n : 0; }
static void avance(Partie *P, int i, int n) { L->pos[i] = borneAvance(P, L->pos[i], L->pos[i] + n); }
static int cible(Partie *P, bool ovni) { int l[MAXJ], n = 0, i = T->vedette; TOUS(o) if (o != i && L->volcan[o] < 0 && L->pos[o] < SOMMET && (ovni ? L->pos[o] != L->pos[i] : L->pos[o] > 0)) l[n++] = o; return n ? l[entier(ALEA, 0, n - 1)] : -1; }
static void pose(Partie *P) {
	int i = T->vedette, c = L->pos[i], ty = c < SOMMET ? L->c[c] : ID_VIDE, n, o; if (c >= 71) { fini(P); return; } if (L->eruption && ty > ID_VIDE && ty != ID_ERUPTION) { n = 4 * L->eruption; recule(P, i, n); DIRE("subit l'éruption : recule de %d cases !", n); effet(P, AP_FINI); return; }
	switch (ty) {
		case ID_P4: case ID_P5: case ID_P6: n = 4 + ty - ID_P4; avance(P, i, n); DIRE("avance de %d cases !", n); break; case ID_M4: recule(P, i, 4); DIRE("recule de 4 cases..."); break; case ID_BLEUE: n = entier(ALEA, 16, 18); avance(P, i, n); DIRE("est propulsé par la statue bleue : %d cases !", n); break; case ID_ROUGE: recule(P, i, 18); DIRE("est renvoyé 18 cases en arrière par la statue rouge !"); break;
		case ID_DINO: if (hasard(ALEA) < .5f) { avance(P, i, 10); DIRE("s'envole avec le ptérodactyle : 10 cases en avant !"); } else { n = entier(ALEA, 4, 9); recule(P, i, n); DIRE("fuit le T-rex et recule de %d cases !", n); } break;
		case ID_TORNADE: o = cible(P, false); if (o < 0) DIRE("lance la tornade... mais personne n'est touché."); else { n = entier(ALEA, 4, 6); recule(P, o, n); DIRE("déclenche une tornade : %s recule de %d cases !", P->j[o].nom, n); } break; case ID_OVNI: o = cible(P, true); if (o < 0) DIRE("voit passer un OVNI... qui repart sans personne."); else { L->pos[i] = L->pos[o]; L->pos[o] = c; DIRE("est échangé avec %s par l'OVNI !", P->j[o].nom); } break;
		case ID_ERUPTION: L->eruption++; DIRE("réveille le volcan ! Jusqu'à la fin du tour, les cases spéciales font reculer de %d.", 4 * L->eruption); break; case ID_CRANE: L->volcan[i] = 0; DIRE("tombe sur le crâne... direction le volcan !"); break; case ID_SEUL: DIRE("joue seul contre tous : +10 cases s'il gagne !"); effet(P, AP_SEUL); return;
		case ID_DUEL: { bool q = false; TOUS(k) q |= k != i && L->volcan[k] < 0 && L->pos[k] < SOMMET; if (!q) { DIRE("cherche un adversaire pour un duel... personne n'est disponible."); break; } DIRE("choisit son adversaire : le gagnant avance de 7, le perdant recule de 7."); demande(P, IL_DUEL); return; } default: fini(P); return; }
	effet(P, AP_FINI);
}
void ileJoue(Partie *P, int i, int v) {
	if (i != T->aQui) return; switch (T->phase) {
		case IL_LANCE: lance(P); break; case IL_DEFI: L->de = entier(ALEA, 1, 6); T->lances++; T->aQui = -1; T->texte[0] = 0; phase(P, IL_ROULE, 1300); break;
		case IL_CHEMIN: if (v < 0) v = entier(ALEA, 0, 1); if (v > 1) return; L->choix = v; L->casse = entier(ALEA, 0, 1); L->ok = v != L->casse; DIRE(L->ok ? "traverse sur les %s sans encombre !" : "voit les %s céder... il traverse à la nage et s'arrête là.", v ? "tonneaux" : "caisses"); T->aQui = -1; phase(P, IL_RESULTAT, 2200); break;
		case IL_DUEL: if (v < 0) { TOUS(k) if (k != i && L->volcan[k] < 0 && L->pos[k] < SOMMET && (v < 0 || L->pos[k] > L->pos[v])) v = k; } if (v < 0 || v >= P->n || v == i || L->volcan[v] >= 0 || L->pos[v] >= SOMMET) return; T->adv = v; T->aQui = -1; L->but = 3; partieMini(P, 1u << i | 1u << v, -1); break; default: break; }
}
void ileTick(Partie *P) {
	if (!T->fin || P->t < T->fin) return; int i = T->vedette; switch (T->phase) {
		case IL_INTRO: tour(P); break; case IL_LANCE: case IL_DEFI: case IL_CHEMIN: case IL_DUEL: ileJoue(P, T->aQui, -1); break; case IL_DES: if (L->volcan[i] >= 0) { L->depart = L->volcan[i]; int c = L->volcan[i] + T->valeur; L->volcan[i] = c > 9 ? 9 : c; L->apres = AP_VOLCAN; T->texte[0] = 0; phase(P, IL_BOUGE, (L->volcan[i] - L->depart) * 300 + 200); } else marche(P, T->valeur, false); break;
		case IL_BOUGE: if (L->apres == AP_VOLCAN) { if (VOLCAN[L->volcan[i]] == 1) { int c = L->volcan[i] + 4; L->volcan[i] = c > 9 ? 9 : c; DIRE("+4 dans le volcan !"); effet(P, AP_SORTIE); } else sortie(P); } else if (L->apres == AP_DEFI) defi(P); else pose(P); break; case IL_ROULE: resout(P); break; case IL_RESULTAT: apresDefi(P); break;
		case IL_EFFET: if (L->apres == AP_SORTIE) sortie(P); else if (L->apres == AP_SEUL) { L->but = 2; partieMini(P, tousMasque(P), -1); } else fini(P); break; default: suivant(P); }
}
void ileResultat(Partie *P) {
	int i = T->vedette; if (L->but == 1) { static const uint8_t D[3] = {6, 3, 2}; int der = 0; TOUS(k) if (P->place[k] > der) der = P->place[k]; TOUS(k) L->bonus[k] = P->place[k] < der && P->place[k] < 3 ? D[P->place[k]] : 0; ordreDuMini(P, L->ordre); return; }
	if (L->but == 2) { L->ok = seulGagne(P, i); if (L->ok) { P->gain[i] = 10; avance(P, i, 10); } } else { L->ok = P->place[i] < P->place[T->adv]; if (L->ok) { P->gain[i] = 7; P->gain[T->adv] = -7; avance(P, i, 7); recule(P, T->adv, 7); } } scores(P);
}
void ileSuite(Partie *P) { if (L->but == 1) { L->rang = -1; suivant(P); return; } if (L->but == 2) DIRE(L->ok ? "gagne seul contre tous : 10 cases en avant !" : "perd contre les autres... rien ne bouge."); else if (L->ok) DIRE("gagne le duel : +7 cases, %s recule de 7 !", P->j[T->adv].nom); else DIRE("ne gagne pas le duel... rien ne bouge."); effet(P, AP_FINI); }
