#include "succes.h"
const Succes SUCCES[NB_SUCCES] = {
	{"C'est parti !", "Finir une partie", SU_PARTIES, 1, 10, 0, "Casquette à hélice"},
	{"Habitué", "Finir 10 parties", SU_PARTIES, 10, 11, 0, "Toque de chef"},
	{"Pilier de RzParty", "Finir 50 parties", SU_PARTIES, 50, 0, 7, "Ailes"},
	{"Première victoire", "Gagner une partie", SU_VICTOIRES, 1, 0, 0, 0},
	{"Champion", "Gagner 10 parties", SU_VICTOIRES, 10, 0, 6, "Médaille"},
	{"Légende", "Gagner 50 parties", SU_VICTOIRES, 50, 15, 0, "Auréole"},
	{"En feu", "Gagner 3 parties d'affilée", SU_SERIE, 3, 12, 0, "Chapeau de sorcier"},
	{"Bon réflexe", "Gagner 25 manches", SU_MANCHES, 25, 0, 0, 0},
	{"Machine à gagner", "Gagner 100 manches", SU_MANCHES, 100, 0, 0, 0},
	{"Curieux", "Essayer 10 mini-jeux différents", SU_MINIS, 10, 0, 0, 0},
	{"Collectionneur", "Essayer 30 mini-jeux différents", SU_MINIS, 30, 14, 0, "Champignon"},
	{"Explorateur", "Finir 5 modes différents", SU_MODES, 5, 13, 0, "Couronne de fleurs"},
	{"Tour complet", "Finir 15 modes différents", SU_MODES, 15, 0, 0, 0},
	{"Fêtard", "Aller au bout d'une Soirée RzParty", SU_SOIREES, 1, 0, 0, 0},
	{"Noctambule", "Aller au bout de 5 Soirées", SU_SOIREES, 5, 0, 0, 0},
	{"Roi de la soirée", "Gagner une Soirée RzParty", SU_SOIREES_G, 1, 0, 0, 0},
};
int succesValeur(const Compteurs *c, int parties, int victoires, int k) {
	int v = 0; switch (SUCCES[k].compte) { case SU_PARTIES: v = parties; break; case SU_VICTOIRES: v = victoires; break; case SU_SERIE: v = c->record; break; case SU_MANCHES: v = c->manches; break; case SU_MINIS: v = __builtin_popcountll(c->minis); break; case SU_MODES: v = __builtin_popcount(c->modes); break; case SU_SOIREES: v = c->soirees; break; case SU_SOIREES_G: v = c->gagnees; break; }
	return v < SUCCES[k].cible ? v : SUCCES[k].cible;
}
void succesManche(Compteurs *c, int mini, bool gagne) { if (mini >= 0 && mini < NB_MG) c->minis |= 1ull << mini; if (gagne && c->manches < 65535) c->manches++; }
uint32_t succesPartie(Compteurs *c, int parties, int victoires, int mode, bool gagne, int soiree) {
	if (mode >= 0 && mode < NB_MODES) c->modes |= 1u << mode; if (!gagne) c->serie = 0; else if (c->serie < 255) c->serie++; if (c->serie > c->record) c->record = c->serie;
	if (soiree && c->soirees < 255) c->soirees++; if (soiree > 1 && c->gagnees < 255) c->gagnees++;
	uint32_t neufs = 0; for (int k = 0; k < NB_SUCCES; k++) if (!(c->faits >> k & 1) && succesValeur(c, parties, victoires, k) >= SUCCES[k].cible) neufs |= 1u << k; c->faits |= neufs; return neufs;
}
int succesPour(bool extra, int v) { if (v) for (int k = 0; k < NB_SUCCES; k++) if ((extra ? SUCCES[k].extra : SUCCES[k].chapeau) == v) return k; return -1; }
bool succesPorte(const Compteurs *c, bool extra, int v) { int k = succesPour(extra, v); return k < 0 || (c && (c->faits >> k & 1)); }
