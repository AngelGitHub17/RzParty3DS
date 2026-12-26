// Écran du bas : menus, salon, éditeur de personnage et commandes des mini-jeux.
#include "appli.h"
#include "liaison.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

Ecran ecran = A_TITRE; int fiche = -1; Avatar avEdit; bool pause_, demo;
static int profilEdit = -1, onglet; static char nomEdit[NOM_MAX * 4]; static uint32_t alea = 1; static bool versLigne; static int saisie;
static const uint32_t ENCRES[5] = {0xF0483E, 0x2F7BEF, 0x2DB866, 0xF2B705, 0x9257E8};

static void fond(void) {
	C2D_DrawRectangle(0, 0, .5f, 320, 240, c2(0x9AD6FB, 255), c2(0x9AD6FB, 255), c2(CIEL, 255), c2(CIEL, 255));
	for (int i = 0; i < 3; i++) { float x = fmodf(i * 150 + temps * 5, 420) - 60, y = 30 + i * 84; ovale(x, y, .5f, 90, 26, c2(BLANC, 90)); ovale(x + 20, y - 13, .5f, 46, 34, c2(BLANC, 90)); }
}
static void entete(const char *t) { rect(0, 0, 320, 27, ENCRE, 255); texte(160, 4, 17, BLANC, 1, "%s", t); }
static bool retour(void) { bool r = bouton(4, 2, 62, 25, "Retour", 13, BLANC, B_MUET) || (E.bas & KEY_B); if (r) son(S_RETOUR, .7f, 1); return r; }

// ───────────── Menus ─────────────
static void copieReglages(bool versP) {
	if (versP) { P.regle = S.regle; P.viesDepart = S.vies; P.cible = S.cible; P.diff = S.diff; for (int i = 0; i < NB_MG; i++) P.choisis[i] = S.choisis[i]; }
	else { S.regle = P.regle; S.vies = P.viesDepart; S.cible = P.cible; S.diff = P.diff; for (int i = 0; i < NB_MG; i++) S.choisis[i] = P.choisis[i]; }
}
static void ouvreEdit(int profil) {
	profilEdit = profil; onglet = 0; ecran = A_EDIT;
	if (profil >= 0) { avEdit = S.p[profil].av; snprintf(nomEdit, sizeof nomEdit, "%s", S.p[profil].nom); } else { avEdit = avatarHasard(&alea); snprintf(nomEdit, sizeof nomEdit, "Joueur %d", (int)S.nProfils + 1); }
}
static void titreBas(void) {
	fond();
	if (bouton(40, 22, 240, 52, "Jouer sur cette console", 20, VERT, 0)) { son(S_VALIDE, .8f, 1); versLigne = false; ecran = A_SALON; if (!P.n) { copieReglages(true); if (S.nProfils) partieAjoute(&P, S.p[0].nom, S.p[0].av, false, 0, 0); else ouvreEdit(-1); } }
	if (bouton(40, 80, 240, 46, "Jouer en ligne", 20, 0x2F7BEF, 0)) { son(S_VALIDE, .8f, 1); versLigne = true; P.n = 0; copieReglages(true); if (S.nProfils) ecran = A_LIGNE; else ouvreEdit(-1); }
	if (bouton(40, 132, 240, 34, "Records", 16, SOLEIL, 0)) ecran = A_RECORDS;
	if (bouton(40, 172, 116, 34, S.musique ? "Musique : oui" : "Musique : non", 14, BLANC, 0)) { S.musique ^= 1; sauveEcrit(); }
	if (bouton(164, 172, 116, 34, S.bruits ? "Bruitages : oui" : "Bruitages : non", 14, BLANC, 0)) { S.bruits ^= 1; sauveEcrit(); }
	texte(160, 216, 12.5f, DOUX, 1, "DidiKaria - NounoursCorp - version " VERSION);
}
static void change(void) { copieReglages(false); if (P.enLigne) ligneReglages(); }
static int grille(int o, bool plus) {          // les huit places ; renvoie celle qu'on touche
	int touche = -1;
	for (int i = 0; i < MAXJ; i++) { float x = 6 + (i % 4) * 78, y = 32 + (i / 4) * 58; bool plein = i < P.n, e;
		if (zone(x, y, 74, 50, plein || (plus && i == P.n) ? o : B_MORT, &e)) touche = i;
		float d = e ? 2 : 0;
		if (plein) { bool abs = P.enLigne && LG.absent[i], moi = P.enLigne && i == P.moi; carte(x, y + d, 74, 50, abs ? 0xD5DEE8 : moi ? 0xFFF1C4 : BLANC); arrondi(x + 3, y + d + 3, 68, 5, 2.5f, teinte(P.j[i].av.corps)); tete(x + 37, y + d + 23, 10, &P.j[i].av, abs); float px = 13, w = largeur(px, P.j[i].nom); if (w > 68) px *= 68 / w; texte(x + 37, y + d + 42 - px * .56f, px, ENCRE, 1, "%s", P.j[i].nom); if (P.j[i].bot || abs || moi) texte(x + 70, y + d + 8, 9.5f, DOUX, 2, "%s", P.j[i].bot ? "bot" : abs ? "absent" : "toi"); }
		else { arrondi(x, y + d, 74, 50, 9, plus && i == P.n ? 0xE3F3FF : 0xBFE3FB); if (plus && i == P.n) texte(x + 37, y + d + 7, 30, VERT, 1, "+"); } }
	return touche;
}
static void reglages(int o) {
	char b[40]; bool vies = P.regle == REGLE_VIES; snprintf(b, 40, vies ? "%d vies" : "%d points", vies ? P.viesDepart : P.cible);
	texte(56, 149, 11.5f, DOUX, 1, "Règle"); texte(160, 149, 11.5f, DOUX, 1, "Niveau des bots"); texte(264, 149, 11.5f, DOUX, 1, "Mini-jeux");
	if (bouton(6, 162, 100, 32, b, 15, BLANC, o)) { int e = vies ? (P.viesDepart - 3) / 2 : 3 + (P.cible - 5) / 5; e = (e + 1) % 6; if (e < 3) { P.regle = REGLE_VIES; P.viesDepart = 3 + e * 2; } else { P.regle = REGLE_SCORE; P.cible = (e - 2) * 5; } change(); }
	static const char *D[3] = {"Facile", "Moyen", "Difficile"}; if (bouton(110, 162, 100, 32, D[P.diff], 15, BLANC, o)) { P.diff = (P.diff + 1) % 3; change(); }
	int c = 0; for (int i = 0; i < NB_MG; i++) c += P.choisis[i]; snprintf(b, 40, "%d sur %d", c, NB_MG); if (bouton(214, 162, 100, 32, b, 15, BLANC, o)) ecran = A_MINIS;
}
static void salonBas(bool actif) {
	fond(); entete("Qui joue ?"); int o = actif ? 0 : B_MORT | B_SANSFOC; if (actif && retour()) { ecran = A_TITRE; return; }
	int r = grille(o, true); if (r >= 0) { if (r < P.n) { fiche = r; ecran = A_FICHE; } else ecran = A_AJOUT; }
	reglages(o);
	if (bouton(6, 199, 104, 37, "+ un bot", 15, SOLEIL, P.n < MAXJ ? o : B_MORT)) partieAjouteBot(&P);
	if (bouton(114, 199, 200, 37, P.n < 2 ? "Il faut 2 joueurs" : "Lancer la partie", 18, VERT, P.n < 2 ? B_MORT : o) || (actif && P.n >= 2 && (E.bas & KEY_START))) { son(S_VALIDE, .9f, 1); for (int i = 0; i < P.n; i++) if (P.j[i].profil >= 0) { S.p[P.j[i].profil].parties++; } sauveEcrit(); partieLance(&P, (uint32_t)svcGetSystemTick() | 1); ecran = A_PARTIE; }
}
static void ajoutBas(void) {
	fond(); entete("Ajouter un joueur"); if (retour()) { ecran = A_SALON; return; } int k = 0;
	for (int i = 0; i < S.nProfils; i++) { bool pris = false; for (int q = 0; q < P.n; q++) pris |= P.j[q].profil == i; float x = 8 + (k % 2) * 154, y = 34 + (k / 2) * 37; k++;
		if (bouton(x, y, 150, 34, S.p[i].nom, 16, BLANC, pris ? B_MORT : 0)) { partieAjoute(&P, S.p[i].nom, S.p[i].av, false, 0, i); ecran = A_SALON; return; } tete(x + 17, y + 17, 8, &S.p[i].av, pris); }
	if (!k) texte(160, 80, 16, ENCRE, 1, "Crée ton personnage pour jouer !");
	if (bouton(8, 192, 186, 42, "Nouveau personnage", 17, VERT, S.nProfils >= MAXPROFILS ? B_MORT : 0)) ouvreEdit(-1);
	if (bouton(200, 192, 112, 42, "Un bot", 17, SOLEIL, 0)) { partieAjouteBot(&P); ecran = A_SALON; }
}
static void ficheBas(void) {
	if (fiche < 0 || fiche >= P.n) { ecran = A_SALON; return; } Joueur *j = &P.j[fiche]; fond(); entete(j->nom); if (retour()) { ecran = A_SALON; return; }
	if (j->bot) { texte(160, 44, 17, ENCRE, 1, "Bot %s", NOMS_PERSOS[j->perso]); static const char *Q[4] = {"Joue proprement, sans risque inutile.", "Rapide et téméraire, quitte à se tromper.", "Prend son temps et se trompe rarement.", "Imprévisible : génial ou à côté."}; texte(160, 68, 14, DOUX, 1, "%s", Q[j->perso]);
		if (bouton(40, 100, 240, 44, "Changer de caractère", 17, SOLEIL, 0)) { j->perso = (j->perso + 1) % NB_PERSOS; for (int k = 0; k < 4; k++) { const char *n = NOMS_BOTS[j->perso][k]; bool pris = false; for (int i = 0; i < P.n; i++) pris |= i != fiche && !strcmp(P.j[i].nom, n); if (!pris) { snprintf(j->nom, sizeof j->nom, "%s", n); break; } } }
		if (bouton(40, 148, 240, 38, "Changer d'allure", 16, BLANC, 0)) j->av = avatarHasard(&alea); }
	else { Profil *p = &S.p[j->profil]; texte(160, 44, 17, ENCRE, 1, "%d partie%s, %d victoire%s", p->parties, p->parties > 1 ? "s" : "", p->victoires, p->victoires > 1 ? "s" : "");
		if (bouton(40, 82, 240, 50, "Modifier le personnage", 18, SOLEIL, 0)) { ouvreEdit(j->profil); return; } }
	if (bouton(40, 192, 240, 42, "Retirer de la partie", 17, ROUGE, 0)) { partieRetire(&P, fiche); scOublie(); fiche = -1; ecran = A_SALON; }
}
static const char *const ONG[8] = {"Couleur", "Accent", "Forme", "Yeux", "Bouche", "Chapeau", "Accessoire", "Motif"};
static const char *const CHOIX[8][11] = {{0}, {0}, {"Rond", "Grand", "Carré", "Poire"}, {"Ronds", "Joyeux", "Malicieux", "Surpris", "Endormis", "Avec cils", "Étoiles"}, {"Sourire", "Grand rire", "Étonné", "Langue", "Neutre", "Lapin", "Bisou"},
	{"Aucun", "Casquette", "Couronne", "Pointu", "Bonnet", "Nœud", "Feuille", "Haut-de-forme", "Chat", "Cornes"}, {"Aucun", "Lunettes", "Écharpe", "Moustache", "Nœud papillon", "Cape"}, {"Aucun", "Ventre clair", "Taches", "Rayures"}};
static void editBas(void) {
	fond(); entete(nomEdit); if (retour()) { ecran = versLigne ? (S.nProfils ? A_LIGNE : A_TITRE) : P.n || S.nProfils ? A_SALON : A_TITRE; return; }
	for (int i = 0; i < 8; i++) if (bouton(4, 31 + i * 20.5f, 88, 21, ONG[i], 13, i == onglet ? SOLEIL : BLANC, 0)) onglet = i;
	if (E.bas & KEY_R) onglet = (onglet + 1) % 8;
	if (E.bas & KEY_L) onglet = (onglet + 7) % 8;
	carte(98, 32, 217, 158, BLANC); uint8_t *v = (uint8_t *)&avEdit; static const uint8_t PL[8] = {0, 1, 2, 3, 4, 5, 6, 7}; v += PL[onglet];
	if (onglet < 2) for (int i = 0; i < NB_COULEURS; i++) { float x = 109 + (i % 5) * 41, y = 42 + (i / 5) * 48; bool e; if (zone(x, y, 34, 34, 0, &e)) *v = i; if (*v == i) disque2(x + 17, y + 17, .5f, 20, c2(ENCRE, 255)), disque2(x + 17, y + 17, .5f, 17.5f, c2(BLANC, 255)); disque2(x + 17, y + 17, .5f, e ? 13 : 15, c2(PALETTE[i], 255)); }
	else for (int i = 0; CHOIX[onglet][i]; i++) if (bouton(104 + (i % 2) * 104, 38 + (i / 2) * 29.5f, 101, 28, CHOIX[onglet][i], 14, *v == i ? SOLEIL : NUAGE, 0)) *v = i;
	if (bouton(4, 199, 88, 37, "Au hasard", 15, BLANC, 0) || (E.bas & KEY_Y)) avEdit = avatarHasard(&alea);
	if (bouton(98, 199, 92, 37, "Prénom", 15, BLANC, 0) || (E.bas & KEY_X)) saisie = 1;
	if (bouton(196, 199, 120, 37, "C'est moi !", 17, VERT, 0) || (E.bas & KEY_START)) {
		bool neuf = profilEdit < 0; if (neuf) { if (S.nProfils >= MAXPROFILS) return; profilEdit = S.nProfils++; memset(&S.p[profilEdit], 0, sizeof(Profil)); }
		S.p[profilEdit].av = avEdit; snprintf(S.p[profilEdit].nom, sizeof S.p[0].nom, "%s", nomEdit); sauveEcrit(); son(S_VALIDE, .8f, 1);
		if (versLigne) { J.moi = profilEdit; jetonsEcrit(); } else if (neuf) partieAjoute(&P, nomEdit, avEdit, false, 0, profilEdit); else for (int i = 0; i < P.n; i++) if (P.j[i].profil == profilEdit) { P.j[i].av = avEdit; snprintf(P.j[i].nom, sizeof P.j[i].nom, "%s", nomEdit); }
		ecran = versLigne ? A_LIGNE : A_SALON; }
}
static void minisBas(void) {
	fond(); entete("Mini-jeux de la partie"); if (retour()) { int c = 0; for (int i = 0; i < NB_MG; i++) c += P.choisis[i]; if (!c) memset(P.choisis, 1, sizeof P.choisis); if (!P.enLigne) copieReglages(false); ecran = P.enLigne ? A_LIGNE : A_SALON; return; }
	for (int i = 0; i < NB_MG; i++) { float x = 6 + (i % 2) * 156, y = 34 + (i / 2) * 41; bool c = P.choisis[i]; if (bouton(x, y, 152, 38, "", 14, c ? COUL_MINI[i] : BLANC, 0)) { P.choisis[i] ^= 1; if (P.enLigne) change(); }
		disque2(x + 18, y + 17, .5f, 10, c2(c ? BLANC : 0xD6E6F5, 255)); if (c) coche(x + 18, y + 17, 9, VERT); float px = 14.5f, w = largeur(px, FICHES[i].nom); if (w > 114) px *= 114 / w; texte(x + 34, y + 17 - px * .56f, px, c ? BLANC : DOUX, 0, "%s", FICHES[i].nom); }
	if (bouton(6, 200, 152, 36, "Tout cocher", 15, BLANC, 0)) { memset(P.choisis, 1, sizeof P.choisis); if (P.enLigne) change(); }
	if (bouton(162, 200, 152, 36, "Tout décocher", 15, BLANC, P.enLigne ? B_MORT : 0)) memset(P.choisis, 0, sizeof P.choisis);
}
static void recordsBas(void) {
	fond(); entete("Records de la console"); if (retour()) { ecran = A_TITRE; return; }
	for (int i = 0; i < NB_MG; i++) { float y = 32 + i * 25.5f; char b[24]; recordTexte(i, S.r[i].v, b, 24); arrondi(6, y, 308, 23, 8, BLANC); arrondi(6, y, 8, 23, 4, COUL_MINI[i]); texte(20, y + 3.5f, 14.5f, ENCRE, 0, "%s", FICHES[i].nom); texte(306, y + 3.5f, 14.5f, S.r[i].v ? 0x16803F : DOUX, 2, "%s", b); if (S.r[i].v) texte(222, y + 5, 12, DOUX, 2, "%s", S.r[i].nom); }
}

// ───────────── En ligne ─────────────
static char codeTape[5]; static bool saisitCode; static int aRetirer = -1; static bool enSalon;
static void ligneAccueil(void) {
	Profil *p = &S.p[J.moi]; bool relie = J.jeton[J.moi][0]; fond(); entete("Jouer en ligne"); if (retour()) { LG.erreur[0] = 0; versLigne = false; ecran = A_TITRE; return; }
	carte(6, 32, 308, 44, BLANC); tete(28, 56, 11, &p->av, false); texte(48, 36, 17, ENCRE, 0, "%s", p->nom); texte(48, 56, 11.5f, relie ? 0x16803F : DOUX, 0, relie ? "Relié à ton profil du site" : "Invité : le site te prête un avatar");
	if (S.nProfils > 1 && bouton(166, 38, 66, 33, "Changer", 13, NUAGE, 0)) { J.moi = (J.moi + 1) % S.nProfils; jetonsEcrit(); }
	if (bouton(236, 38, 72, 33, relie ? "Mon allure" : "Relier", 13, relie ? NUAGE : SOLEIL, 0)) { if (relie) ligneEnvoieAvatar(J.serveur, J.jeton[J.moi], &p->av); else ligneRelie(J.serveur, p->nom, &p->av); return; }
	if (bouton(6, 84, 308, 50, "Créer un salon", 20, VERT, 0)) { son(S_VALIDE, .8f, 1); copieReglages(true); ligneCree(J.serveur, p->nom, J.jeton[J.moi]); return; }
	if (bouton(6, 138, 308, 50, "Rejoindre avec un code", 20, 0x2F7BEF, 0)) { saisitCode = true; codeTape[0] = 0; LG.erreur[0] = 0; return; }
	if (LG.erreur[0]) { arrondi(6, 193, 308, 44, 9, ROUGE); texteL(16, 196, 13.5f, BLANC, 292, LG.erreur); }
	else { char b[130]; snprintf(b, sizeof b, "Serveur : %s", J.serveur); if (bouton(6, 197, 308, 32, b, 13, BLANC, 0)) saisie = 11; }
}
static void ligneCode(void) {
	static const char A[] = "ABCDEFGHJKLMNPQRSTUVWXYZ"; int n = strlen(codeTape); fond(); entete("Code du salon"); if (retour()) { saisitCode = false; return; }      // les mêmes 24 lettres que le site
	for (int i = 0; i < 4; i++) { carte(66 + i * 48, 32, 42, 42, i == n ? 0xFFF1C4 : BLANC); if (i < n) texte(87 + i * 48, 33, 34, ENCRE, 1, "%c", codeTape[i]); }
	for (int i = 0; i < 24; i++) { char l[2] = {A[i], 0}; if (bouton(4 + (i % 8) * 39.3f, 82 + (i / 8) * 38, 36.5f, 36, l, 20, BLANC, n < 4 ? B_RAPIDE : B_MORT) && n < 4) { codeTape[n++] = A[i]; codeTape[n] = 0; } }
	if (bouton(6, 199, 104, 38, "Effacer", 16, BLANC, n ? 0 : B_MORT)) codeTape[n - 1] = 0;
	if (bouton(114, 199, 200, 38, "Rejoindre", 18, VERT, n == 4 ? 0 : B_MORT)) { son(S_VALIDE, .8f, 1); saisitCode = false; ligneRejoint(J.serveur, S.p[J.moi].nom, J.jeton[J.moi], codeTape); }
}
static void ligneSalonBas(void) {
	char b[100]; fond(); snprintf(b, sizeof b, "Salon %s", LG.code); entete(b); if (aRetirer < 0 && retour()) { ligneQuitte(); return; }
	if (aRetirer >= P.n) aRetirer = -1;
	if (aRetirer >= 0) { tete(160, 72, 20, &P.j[aRetirer].av, false); texte(160, 104, 19, ENCRE, 1, "Retirer %s du salon ?", P.j[aRetirer].nom); if (bouton(20, 146, 136, 44, "Non", 18, BLANC, 0) || (E.bas & KEY_B)) aRetirer = -1; else if (bouton(164, 146, 136, 44, "Oui", 18, ROUGE, 0)) { ligneRetire(aRetirer); aRetirer = -1; } return; }
	int r = grille(LG.chef ? 0 : B_MORT, false); if (r >= 0 && r != P.moi) aRetirer = r;
	if (LG.chef) { reglages(0);
		if (bouton(6, 199, 104, 37, "+ un bot", 15, SOLEIL, P.n < MAXJ ? 0 : B_MORT)) ligneBot(P.n % NB_PERSOS);
		if (bouton(114, 199, 200, 37, P.n < 2 ? "On attend tes amis" : "Lancer la partie", 18, VERT, P.n < 2 ? B_MORT : 0) || (P.n >= 2 && (E.bas & KEY_START))) { son(S_VALIDE, .9f, 1); if (!LG.compatible) ligneReglages(); ligneLance(); } }
	else { texte(160, 156, 17, ENCRE, 1, "%s va lancer la partie", LG.nomChef);
		if (!LG.compatible) { arrondi(6, 184, 308, 48, 9, 0xFF8A1F); texteL(16, 187, 13.5f, BLANC, 290, !strcmp(LG.mode, "survie") ? "Certains mini-jeux choisis ne sont pas encore sur 3DS : tu attendras le suivant." : "Le mode choisi n'est pas encore sur 3DS. Demande le mode Survie au chef !"); }
		else { snprintf(b, sizeof b, P.regle == REGLE_VIES ? "Survie, %d vies" : "Survie, premier à %d points", P.regle == REGLE_VIES ? P.viesDepart : P.cible); texte(160, 190, 15, DOUX, 1, "%s", b); } }
}
static void ligneBas(void) {
	if (LG.relie == RL_CHERCHE || LG.etat == LG_CONNEXION || (LG.etat == LG_REPRISE)) {
		fond(); entete(LG.etat == LG_REPRISE ? "Liaison perdue" : "Connexion"); int n = (int)(temps * 3) % 4; texte(160, 84, 20, ENCRE, 1, LG.etat == LG_REPRISE ? "Je reprends ta place%.*s" : "Je contacte le serveur%.*s", n, "..."); texte(160, 116, 14, DOUX, 1, "%s", J.serveur);
		if (bouton(80, 168, 160, 42, "Annuler", 17, BLANC, 0) || (E.bas & KEY_B)) { LG.relie = RL_RIEN; ligneQuitte(); } return; }
	if (LG.relie == RL_CONFIRME || LG.relie == RL_PIN) {
		bool pin = LG.relie == RL_PIN; fond(); entete("Profil du site"); texte(160, 52, 18, ENCRE, 1, "« %s » existe déjà sur le site.", S.p[J.moi].nom); texte(160, 82, 18, ENCRE, 1, "C'est toi ?");
		if (bouton(20, 124, 280, 46, pin ? "Oui, je donne mon code PIN" : "Oui, c'est moi", 18, VERT, 0)) { if (pin) saisie = 21; else ligneConfirme(NULL); } if (bouton(20, 178, 280, 40, "Non, je change de prénom", 16, BLANC, 0)) { LG.relie = RL_RIEN; ligneQuitte(); ouvreEdit(J.moi); } return; }
	if (LG.etat == LG_SALON && P.enLigne) ligneSalonBas(); else if (saisitCode) ligneCode(); else ligneAccueil();
}
static void ligneSuit(void) {                  // l'écran suit ce que dit le serveur
	if (LG.relie == RL_FAIT) { if (LG.jeton[0]) { memcpy(J.jeton[J.moi], LG.jeton, JETON); jetonsEcrit(); LG.jeton[0] = 0; } LG.relie = RL_RIEN; son(S_JUSTE, .8f, 1); snprintf(LG.info, sizeof LG.info, "C'est fait : ton profil est à jour sur le site."); LG.infoA = (uint32_t)osGetTime(); }
	if (LG.relie == RL_ERREUR) { LG.relie = RL_RIEN; son(S_FAUX, .6f, 1); }
	if (LG.etat == LG_RIEN && !strncmp(LG.erreur, "Ce profil n'existe plus", 23) && J.jeton[J.moi][0]) { J.jeton[J.moi][0] = 0; jetonsEcrit(); }        // le profil a été supprimé sur le site : on redevient invité
	if (P.enLigne) { enSalon = true; if (LG.etat == LG_PARTIE && ecran != A_PARTIE) { ecran = A_PARTIE; pause_ = false; aRetirer = -1; } if (LG.etat == LG_SALON && ecran == A_PARTIE) ecran = A_LIGNE; if (ecran == A_MINIS && !LG.chef) ecran = A_LIGNE; }
	else if (enSalon) { enSalon = false; pause_ = false; aRetirer = -1; saisitCode = false; copieReglages(true); if (ecran == A_PARTIE || ecran == A_MINIS) ecran = A_LIGNE; if (LG.erreur[0]) son(S_FAUX, .6f, 1); }
}
static void bandeauInfo(void) { if (LG.info[0] && (uint32_t)osGetTime() - LG.infoA < 3500 && (P.enLigne || ecran == A_LIGNE)) { float l = fminf(312, largeur(14, LG.info) + 24), px = 14, w = largeur(14, LG.info); if (w > 292) px *= 292 / w; arrondi(160 - l / 2, 30, l, 26, 10, ENCRE); texte(160, 43 - px * .56f, px, BLANC, 1, "%s", LG.info); } }

// ───────────── Partie ─────────────
static void joue(int h, int v) { if (P.enLigne) ligneJoue(v); else partieJoue(&P, h, v); }
static void barre(uint32_t r, uint32_t total, uint32_t c) { arrondi(8, 6, 304, 10, 5, BLANC); float l = 304 * borne((float)r / total, 0, 1); if (l > 10) arrondi(8, 6, l, 10, 5, r < 5000 ? ROUGE : c); }
static bool grosBouton(const char *t, uint32_t c, bool actif) { bool e, r = zone(30, 60, 260, 130, B_RAPIDE | B_MUET | B_SANSFOC | (actif ? 0 : B_MORT), &e); e |= actif && (E.tenu & KEY_A); uint32_t f = actif ? c : melange(c, CIEL, .6f); arrondi(30, 70, 260, 130, 40, melange(f, ENCRE, .3f)); arrondi(30, e ? 67 : 60, 260, 130, 40, f); texte(160, (e ? 67 : 60) + 42, 42, BLANC, 1, "%s", t); return r || (actif && (E.bas & KEY_A)); }
static void rienAFaire(const char *s) { texte(160, 104, 18, ENCRE, 1, "%s", s); }

static char saisi[5]; static int serieTour = -1;
static void jeuCalcul(int h) {
	Mini *m = &P.m; barre(reste(m->fin, m->t), D_CALCUL, COUL_MINI[1]); int cle = P.manche * 4096 + P.passe * 512 + m->index[h]; if (cle != serieTour) { serieTour = cle; saisi[0] = 0; }
	carte(8, 24, 138, 92, BLANC); { float px = 30, w = largeur(px, m->q.texte); if (w > 126) px *= 126 / w; texte(77, 32, px, ENCRE, 1, "%s", m->q.texte); }
	arrondi(28, 72, 98, 36, 9, NUAGE); texte(77, 73, 28, 0x2F7BEF, 1, "%s", saisi[0] ? saisi : fmodf(temps, 1) < .5f ? "_" : " ");
	bool recent = m->flashA[h] && m->t - m->flashA[h] < 700; if (recent) { bool ok = m->flash[h] > 0; arrondi(8, 124, 138, 34, 10, ok ? VERT : ROUGE); texte(77, 131, 18, BLANC, 1, ok ? "Juste !" : "Raté..."); } else texte(77, 130, 17, ENCRE, 1, "%d juste%s", m->score[h], m->score[h] > 1 ? "s" : "");
	texte(77, 170, 12.5f, DOUX, 1, "A : OK    B : effacer"); 
	static const char *K[12] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "<", "0", "OK"}; bool foc = uiFocus(); int n = strlen(saisi);
	for (int i = 0; i < 12; i++) if (bouton(154 + (i % 3) * 54, 24 + (i / 3) * 52, 51, 49, K[i], i == 11 ? 20 : 24, i == 11 ? VERT : i == 9 ? NUAGE : BLANC, B_RAPIDE | B_MUET)) {
		if (i == 9) { if (n) saisi[--n] = 0; son(S_TIC, .6f, .8f); } else if (i == 11) { if (n) { int v = 0; sscanf(saisi, "%d", &v); joue(h, v); } } else if (n < 3) { saisi[n] = K[i][0]; saisi[n + 1] = 0; son(S_TIC, .6f, 1); } }
	if (!foc && (E.bas & (KEY_A | KEY_START)) && saisi[0]) { int v = 0; sscanf(saisi, "%d", &v); joue(h, v); }
	if ((E.bas & KEY_B) && n) saisi[n - 1] = 0;
}
static void jeuCouleurs(int h) {
	Mini *m = &P.m; barre(reste(m->fin, m->t), D_COULEURS, COUL_MINI[5]); bool blo = m->t < m->bloque[h]; Couleurs c = m->c;
	carte(66, 24, 188, 52, BLANC); if (blo) texte(160, 36, 24, ROUGE, 1, "Bloqué !"); else texte(160, 27, 38, ENCRES[c.encre], 1, "%s", NOMS_COULEURS[c.mot]);
	static const float PX[4][2] = {{95, 84}, {24, 134}, {166, 134}, {95, 184}}; static const u32 T[4] = {KEY_X, KEY_Y, KEY_A, KEY_B}; static const char *L[4] = {"X", "Y", "A", "B"};      // même disposition que les boutons de la console
	for (int i = 0; i < 4; i++) { bool r = bouton(PX[i][0], PX[i][1], 130, 48, NOMS_COULEURS[c.choix[i]], 19, ENCRES[c.choix[i]], B_RAPIDE | B_MUET | B_SANSFOC | (blo ? B_MORT : 0)); if (!blo) texte(PX[i][0] + 8, PX[i][1] + 3, 11.5f, BLANC, 0, "%s", L[i]); if ((r || (E.bas & T[i])) && !blo) { joue(h, c.choix[i]); return; } }
	texte(262, 40, 17, ENCRE, 0, "%d", m->score[h]);
}
static void jeuTaupes(int h) {
	Mini *m = &P.m; C2D_DrawRectSolid(0, 0, .5f, 320, 240, c2(0x9BD63C, 255)); barre(reste(m->fin, m->t), D_TAUPES, COUL_MINI[2]);
	for (int i = 0; i < TROUS; i++) { float x = 4 + (i % 3) * 105, y = 20 + (i / 3) * 73, cx = x + 51, cy = y + 48; if (zone(x, y, 102, 71, B_RAPIDE | B_MUET | B_SANSFOC, NULL)) joue(h, i);
		ovale(cx - 45, cy - 14, .5f, 90, 34, c2(0x7E5232, 255)); ovale(cx - 38, cy - 10, .5f, 76, 25, c2(0x43281A, 255));
		for (int k = 0; k < MAXTAUPES; k++) { const Taupe *t = &m->taupes[k]; if (!t->on || t->trou != i) continue; float mo = lisse((m->t - t->de) / 110.f); if (m->t > t->a) mo = 1 - lisse((m->t - t->a) / 110.f); bool ko = m->tapee[h][t->id]; if (ko) mo *= .55f; if (mo < .05f) continue; uint32_t c = t->doree ? 0xFFC930 : 0xA8694A; float H = 48 * mo, l = ko ? 29 : 25, ty = cy + 4 - H;
			C2D_DrawRectSolid(cx - l, ty + 18 * mo, .5f, 2 * l, H - 16 * mo, c2(c, 255)); ovale(cx - l, ty, .5f, 2 * l, 40 * mo, c2(c, 255)); ovale(cx - l, cy - 4, .5f, 2 * l, 15, c2(c, 255));
			for (int q = -1; q <= 1; q += 2) { if (ko) { C2D_DrawLine(cx + q * 9 - 4, ty + 10, c2(ENCRE, 255), cx + q * 9 + 4, ty + 18, c2(ENCRE, 255), 2.4f, .5f); C2D_DrawLine(cx + q * 9 + 4, ty + 10, c2(ENCRE, 255), cx + q * 9 - 4, ty + 18, c2(ENCRE, 255), 2.4f, .5f); } else { ovale(cx + q * 9 - 4.5f, ty + 8 * mo, .5f, 9, 11 * mo, c2(BLANC, 255)); disque2(cx + q * 8.5f, ty + 14.5f * mo, .5f, 2.7f, c2(ENCRE, 255)); } }
			ovale(cx - 6, ty + 19 * mo, .5f, 12, 8 * mo, c2(0xFF7A9A, 255)); } }
	if (m->flashA[h] && m->t - m->flashA[h] < 500) { int f = m->flash[h]; titre(160, 100 - (m->t - m->flashA[h]) * .04f, 34, f > 0 ? SOLEIL : 0xFF8A80, 1, f == 2 ? "+3" : f > 0 ? "+1" : "-1"); }
}
static void jeuEscalier(int h) {
	Mini *m = &P.m;
	if (m->phase == ESC_CACHE) { titre(160, 40, 25, BLANC, 1, "%s", autour(P.j[h].nom)); titre(160, 72, 32, SOLEIL, 1, "%s", P.j[h].nom); texte(160, 120, 15, ENCRE, 1, "Les autres, ne regardez pas !"); if (bouton(50, 158, 220, 54, "C'est moi", 23, VERT, 0) || (!uiFocus() && (E.bas & KEY_A))) partieSuite(&P); return; }
	if (m->phase == ESC_CHOIX && m->aQui >= 0) {
		barre(reste(m->finPhase, m->t), 7000, COUL_MINI[4]); texte(160, 26, 17, ENCRE, 1, "%s, combien de marches ?", P.j[h].nom); texte(160, 206, 14, DOUX, 1, "Tu es à la marche %d sur 12", m->hauteur[h]);
		for (int k = 1; k <= 3; k++) { char b[4] = {'+', '0' + k, 0}; if (bouton(8 + (k - 1) * 103, 56, 98, 138, b, 46, k == 1 ? 0x2F7BEF : k == 2 ? 0xF59A1F : ROUGE, B_MUET)) { son(S_VALIDE, .7f, 1); joue(h, k); return; } }
	} else if (m->phase == ESC_REVELE && h >= 0) { bool c = m->coince[h]; titre(160, 70, 40, c ? 0xFF8A80 : 0x7CF29B, 1, c ? "Bloqué !" : "+%d", m->choix[h]); texte(160, 134, 16, ENCRE, 1, c ? "Quelqu'un a choisi le même nombre." : "Personne d'autre n'y a pensé !"); }
	else rienAFaire(P.enLigne && m->phase == ESC_CHOIX ? "C'est noté ! Les autres choisissent..." : "Tout le monde a choisi...");
}
static void jeuGobelets(int h) {
	Mini *m = &P.m; if (m->phase == GOB_CHOIX) barre(reste(m->finPhase, m->t), 6000, COUL_MINI[6]); char b[32]; snprintf(b, 32, "Manche %d sur 4", m->tour); texte(160, 26, 17, ENCRE, 1, "%s", b); int n = m->gobelets; float l = 304.f / n; bool ch = m->phase == GOB_CHOIX && m->choix[h] < 0;
	for (int i = 0; i < n; i++) { float x = 8 + i * l, w = l - 6; bool e; bool r = zone(x, 60, w, 130, ch ? B_RAPIDE | B_MUET : B_MORT, &e); if (r) { son(S_TAPE, .5f, 1.4f); joue(h, i); }
		bool moi = m->choix[h] == i, bon = m->phase == GOB_REVELE && i == m->reponse; carte(x, 60, w, 130, bon ? 0xBFF0CC : moi ? 0xFFE9A8 : ch ? BLANC : 0xDDEBF6); float cx = x + w / 2, g = fminf(w * .36f, 30), y = 88 - (bon ? 14 : 0); if (bon) disque2(cx, 163, .5f, 11, c2(SOLEIL, 255));
		uint32_t c = ch || moi || bon ? ROUGE : 0xE79A95; for (int k = 0; k < 62; k += 2) { float f = g * (.72f + .28f * k / 62); C2D_DrawRectSolid(cx - f, y + k, .5f, 2 * f, 2.2f, c2(k > 26 && k < 40 ? BLANC : c, 255)); } }
	texte(160, 203, 15, DOUX, 1, "%s", ch ? "Touche le bon gobelet" : m->phase == GOB_CHOIX ? "C'est noté !" : m->phase == GOB_REVELE ? "" : "Regarde l'écran du haut");
}
static void jeuBas(void) {
	Mini *m = &P.m; int h = partieHumain(&P); fond();
	if (h < 0 && P.enLigne) { rienAFaire("Tu regardes la partie"); return; }
	if (h < 0) { if (m->id == MG_ESCALIER && P.nHum) { jeuEscalier(-1); return; } rienAFaire("Les bots jouent entre eux"); if (bouton(60, 150, 200, 46, "Voir la fin", 20, VERT, 0)) partieFinRapide(&P); return; }
	switch (m->id) {
		case MG_DEGAINE: { uint8_t g = m->dGenre[h][m->tour - 1]; uint32_t c = m->phase == DEG_GO && !g ? VERT : g == DEG_FAUX || g == DEG_RATE ? ROUGE : g ? 0x2F7BEF : 0xFF9A3C; bool e, r = zone(0, 0, 320, 240, B_RAPIDE | B_MUET | B_SANSFOC, &e); arrondi(12, 20, 296, 204, 24, melange(c, ENCRE, .3f)); arrondi(12, 12, 296, 204, 24, c);
			char b[24]; if (g == DEG_TEMPS) snprintf(b, 24, "%d ms", m->dMs[h][m->tour - 1]); texte(160, 78, 46, BLANC, 1, "%s", g == DEG_FAUX ? "Trop tôt !" : g == DEG_RATE ? "Trop tard !" : g ? b : m->phase == DEG_GO ? "APPUIE !" : "Attends..."); if (!g && m->phase == DEG_ATTENTE) texte(160, 140, 18, BLANC, 1, "N'appuie pas encore !"); if (g == DEG_FAUX) texte(160, 140, 18, BLANC, 1, "Deux secondes de pénalité");
			if (r || (E.bas & (KEY_A | KEY_B | KEY_X | KEY_Y | KEY_L | KEY_R))) joue(h, 0); break; }
		case MG_CALCUL: jeuCalcul(h); break;
		case MG_COULEURS: jeuCouleurs(h); break;
		case MG_TAUPES: jeuTaupes(h); break;
		case MG_CHRONO: { char q[16]; secondes(q, 16, m->cible); texte(160, 14, 22, ENCRE, 1, "Objectif : %s", q); bool ch = m->phase == CH_COURSE && m->appui[h] < 0;
			if (m->phase == CH_RESULTAT) { char a[24]; int e = m->essai[h]; secondes(q, 16, m->appui[h] < 0 ? 0 : m->appui[h]); snprintf(a, 24, "%s", q); titre(160, 78, 44, SOLEIL, 1, "%s", m->appui[h] < 0 ? "Oublié !" : a); secondes(q, 16, e < 0 ? -e : e); texte(160, 144, 19, ENCRE, 1, "%s %s", q, e < 0 ? "trop tôt" : "trop tard"); }
			else { if (grosBouton("STOP", ROUGE, ch)) joue(h, 0); texte(160, 210, 14, DOUX, 1, "%s", m->phase == CH_PRET ? "Prépare-toi..." : ch ? "Compte dans ta tête" : "Arrêté !"); } break; }
		case MG_TREMPLIN: { bool ch = m->phase == TR_COURSE && m->appui[h] < 0 && (int)(m->t - m->depart) <= m->cible; if (m->phase == TR_RESULTAT) { titre(160, 82, 48, m->essai[h] ? SOLEIL : 0xFF8A80, 1, m->essai[h] ? "%d m" : "Chute !", m->essai[h]); texte(160, 148, 18, ENCRE, 1, "Meilleur saut : %d m", m->total[h]); } else { if (grosBouton("SAUTER", 0xFF8A1F, ch)) joue(h, 0); texte(160, 210, 14, DOUX, 1, "%s", m->phase == TR_PRET ? "En piste..." : "Le plus tard possible !"); } break; }
		case MG_ESCALIER: jeuEscalier(h); break;
		case MG_GOBELETS: jeuGobelets(h); break;
	}
}
static void etat(int i, float x, float y) { Joueur *j = &P.j[i]; if (P.regle == REGLE_VIES) { if (j->elimine) { texte(x, y - 8, 14, ROUGE, 2, "Éliminé"); return; } for (int k = 0; k < P.viesDepart; k++) coeur(x - 6 - k * 14, y, 4.6f, P.viesDepart - 1 - k < j->vies ? ROUGE : 0xC6D0DC); } else texte(x, y - 9, 16, ENCRE, 2, "%d / %d", j->score, P.cible); }
static void liste(bool podium_, float y) {
	int nb = 0; for (int i = 0; i < P.n; i++) nb += podium_ || P.participe[i]; float h = fminf(26, 176.f / nb);
	for (int r = 0; r < P.n; r++) for (int i = 0; i < P.n; i++) if ((podium_ ? P.rang[i] : P.participe[i] ? P.place[i] : -1) == r) {
		bool moi = !P.j[i].bot; arrondi(8, y, 304, h - 2.5f, 8, moi ? 0xFFF1C4 : BLANC); float cy = y + (h - 2.5f) / 2; int rang = 1; for (int k = 0; k < P.n; k++) rang += podium_ ? P.rang[k] < r : P.participe[k] && P.place[k] < r;
		texte(24, cy - 9, 16, rang == 1 ? 0xC98500 : DOUX, 1, "%d", rang); tete(47, cy + 1, 7.5f, &P.j[i].av, P.j[i].elimine); texte(62, cy - 9, 16, ENCRE, 0, "%s", P.j[i].nom);
		if (!podium_ && P.gain[i]) texte(196, cy - 8.5f, 15, P.gain[i] < 0 ? ROUGE : 0x16803F, 1, P.gain[i] < 0 ? "-1 vie" : "+%d", P.gain[i]); 
		if (podium_) texte(304, cy - 8.5f, 14.5f, DOUX, 2, P.regle == REGLE_SCORE ? "%d points" : P.gagnant[i] ? "Vainqueur" : "sorti manche %d", P.j[i].score); else etat(i, 304, cy); y += h; }
}
static bool suite(const char *t) { return bouton(60, 199, 200, 38, t, 18, VERT, 0) || (!uiFocus() && (E.bas & (KEY_A | KEY_START))); }
static bool partieLigne(int h) {               // étapes qui dépendent du serveur ; vrai si l'écran est fait
	int id = P.m.id; char b[60];
	if (LG.autre) {
		fond(); entete(LG.nomMini[0] ? LG.nomMini : "Partie en cours"); carte(8, 36, 304, 116, BLANC); texteL(18, 44, 15.5f, ENCRE, 286, LG.nomMini[0] ? LG.regles : "Le chef a choisi un mode de RzParty qui n'est pas encore adapté à la 3DS.");
		arrondi(8, 162, 304, 30, 9, 0xFF8A1F); texte(160, 168, 15, BLANC, 1, "Pas encore sur 3DS : on t'attend au suivant"); if (bouton(80, 200, 160, 34, "Quitter la partie", 15, BLANC, 0)) { ligneQuitte(); ecran = A_LIGNE; } return true; }
	switch (P.etape) {
		case ET_REGLES: { fond(); snprintf(b, sizeof b, "Manche %d", P.manche); entete(b); carte(8, 34, 304, 124, BLANC); texteL(18, 41, 18.5f, ENCRE, 286, FICHES[id].regles); arrondi(8, 165, 304, 27, 9, COUL_MINI[id]); texte(160, 170, 15, BLANC, 1, "%s", FICHES[id].commandes);
			int pr = 0, nb = 0; for (int i = 0; i < P.n; i++) if (P.participe[i]) { nb++; pr += LG.pretA[i]; } snprintf(b, sizeof b, "On attend les autres : %d sur %d", pr, nb);
			if (h >= 0 && !LG.pretA[h]) { snprintf(b, sizeof b, "Je suis prêt (%d s)", (int)(reste(P.finEtape, P.t) + 999) / 1000); if (bouton(50, 199, 220, 38, b, 18, VERT, 0) || (!uiFocus() && (E.bas & (KEY_A | KEY_START)))) { son(S_VALIDE, .8f, 1); lignePret(); } } else texte(160, 206, 16, ENCRE, 1, "%s", h < 0 ? "Tu regardes cette manche" : b); return true; }
		case ET_RESULTATS: fond(); entete("Résultats de la manche"); liste(false, 32); texte(160, 214, 15, ENCRE, 1, "La suite arrive..."); return true;
		case ET_PODIUM: fond(); entete("Fin de la partie"); liste(true, 32);
			if (LG.chef) { if (bouton(8, 207, 150, 31, "Revanche !", 16, VERT, 0)) ligneRejoue(); if (bouton(162, 207, 150, 31, "Salon", 16, BLANC, 0)) ligneSalon(); }
			else { texte(100, 214, 13.5f, ENCRE, 1, "%s décide de la suite", LG.nomChef); if (bouton(212, 207, 100, 31, "Quitter", 15, BLANC, 0)) { ligneQuitte(); ecran = A_LIGNE; } } return true;
		default: return false;
	}
}
static void partieBas(void) {
	if (pause_) { fond(); entete(P.enLigne ? "Menu (la partie continue)" : "Pause"); if (bouton(40, 62, 240, 56, "Reprendre", 22, VERT, 0) || (E.bas & (KEY_START | KEY_B))) pause_ = false; if (bouton(40, 140, 240, 48, "Quitter la partie", 18, ROUGE, 0)) { pause_ = false; if (P.enLigne) { ligneQuitte(); ecran = A_LIGNE; } else ecran = A_SALON; } return; }
	if ((E.bas & KEY_START) && (P.enLigne || (P.etape != ET_REGLES && P.etape != ET_RESULTATS && P.etape != ET_PASSE)) && P.etape != ET_PODIUM) { pause_ = true; return; }
	int h = partieHumain(&P), id = P.m.id;
	if (P.enLigne && partieLigne(h)) return;
	switch (P.etape) {
		case ET_REGLES: { char b[40]; snprintf(b, 40, "Manche %d", P.manche); fond(); entete(b); carte(8, 34, 304, 124, BLANC); texteL(18, 41, 18.5f, ENCRE, 286, FICHES[id].regles); arrondi(8, 165, 304, 27, 9, COUL_MINI[id]); texte(160, 170, 15, BLANC, 1, "%s", FICHES[id].commandes);
			if (P.nHum) { if (suite("C'est parti !")) { son(S_VALIDE, .8f, 1); partieSuite(&P); } } else if (bouton(60, 199, 200, 38, "Voir la fin", 18, VERT, 0)) partieFinRapide(&P); break; }
		case ET_PASSE: fond(); entete(FICHES[id].nom); tete(160, 78, 26, &P.j[h].av, false); titre(160, 108, 30, SOLEIL, 1, "%s", P.j[h].nom); texte(160, 152, 16, ENCRE, 1, P.passe ? "Passe-lui la console !" : "Tu commences !"); if (suite("Je suis prêt")) { son(S_VALIDE, .8f, 1); partieSuite(&P); } break;
		case ET_DECOMPTE: fond(); texte(160, 92, 24, ENCRE, 1, "%s", h >= 0 && P.nHum > 1 && id != MG_ESCALIER ? P.j[h].nom : "Prépare-toi !"); texte(160, 132, 15, DOUX, 1, "%s", FICHES[id].commandes); break;
		case ET_JEU: jeuBas(); break;
		case ET_RESULTATS: fond(); entete("Résultats de la manche"); liste(false, 32); if (P.nHum && !partieHumainsEnVie(&P)) { if (bouton(8, 212, 150, 27, "Regarder la suite", 14, BLANC, 0)) partieSuite(&P); if (bouton(162, 212, 150, 27, "Voir la fin", 14, VERT, 0)) partieFinRapide(&P); } else if (bouton(60, 210, 200, 29, "Continuer", 16, VERT, 0) || (!uiFocus() && (E.bas & (KEY_A | KEY_START)))) partieSuite(&P); break;
		case ET_PODIUM: fond(); entete("Fin de la partie"); liste(true, 32); if (bouton(8, 207, 150, 31, "Revanche !", 16, VERT, 0)) { for (int i = 0; i < P.n; i++) if (P.j[i].profil >= 0) S.p[P.j[i].profil].parties++; sauveEcrit(); partieLance(&P, (uint32_t)svcGetSystemTick() | 1); } if (bouton(162, 207, 150, 31, "Salon", 16, BLANC, 0)) ecran = A_SALON; break;
	}
}

// ───────────── Sons et records selon ce qui se passe ─────────────
static void ambiance(void) {
	static Etape ve = 99; static int vph = -1, vt = -1, vs = -1, vech = -1, vtaupe = -1, vdec = -1; static uint32_t vf[MAXJ]; const Mini *m = &P.m; bool jeu = ecran == A_PARTIE && !(P.enLigne && LG.autre);
	musique(!jeu || P.etape == ET_REGLES ? M_MENU : P.etape == ET_PODIUM ? M_PODIUM : M_JEU, !jeu ? 1 : P.etape == ET_REGLES || P.etape == ET_PASSE ? .55f : P.etape == ET_JEU && (m->id == MG_CHRONO || (m->id == MG_DEGAINE)) ? .22f : .75f);
	if (!jeu) { ve = 99; return; }
	if (P.etape != ve) { ve = P.etape; vph = vt = vs = vech = vdec = -1; vtaupe = m->taupeId; for (int i = 0; i < MAXJ; i++) vf[i] = m->flashA[i];
		if (P.etape == ET_JEU) son(S_GO, .8f, 1);
		if (P.etape == ET_RESULTATS) { son(S_MANCHE, .9f, 1); bool perte = false; for (int i = 0; i < P.n; i++) perte |= P.gain[i] < 0 && !P.j[i].bot && (!P.enLigne || i == P.moi); if (perte) son(S_COEUR, .8f, 1);
			for (int i = 0; i < P.n; i++) if (P.participe[i] && !P.j[i].bot && !demo && !P.enLigne) { int v = 0; if (m->id == MG_DEGAINE) { for (int k = 0; k < 3; k++) if (m->dGenre[i][k] == DEG_TEMPS && (!v || m->dMs[i][k] < v)) v = m->dMs[i][k]; } else if (m->id == MG_ESCALIER) v = P.place[i] == 0 ? S.r[MG_ESCALIER].v + 1 : 0; else v = m->score[i];
				if (m->id == MG_CHRONO) v = m->essaiMin[i];
				if (v > 0 && v < 5000 && recordMieux(m->id, v, S.r[m->id].v)) { P.record[i] = true; S.r[m->id].v = v; snprintf(S.r[m->id].nom, sizeof S.r[0].nom, "%s", P.j[i].nom); } } if (!P.enLigne) sauveEcrit(); }
		if (P.etape == ET_PODIUM) { son(S_BRAVO, 1, 1); if (!demo && !P.enLigne) { for (int i = 0; i < P.n; i++) if (P.gagnant[i] && P.j[i].profil >= 0) S.p[P.j[i].profil].victoires++; sauveEcrit(); } }
		}
	if (P.etape == ET_DECOMPTE) { int s = (reste(P.finEtape, P.t) + 999) / 1000; if (s != vdec) { vdec = s; son(S_BIP, .7f, 1); } return; }
	if (P.etape != ET_JEU) return;
	int h = partieHumain(&P);
	for (int i = 0; i < P.n; i++) if (m->flashA[i] != vf[i]) { vf[i] = m->flashA[i]; if (i == h) { int f = m->flash[i]; if (m->id == MG_TAUPES) son(f == 2 ? S_DORE : f > 0 ? S_TAPE : S_VIDE, .9f, 1); else son(f > 0 ? S_JUSTE : S_FAUX, .8f, 1); } }
	if (m->phase != vph || m->tour != vt) { vph = m->phase; vt = m->tour;
		if (m->id == MG_DEGAINE && vph == DEG_GO) son(S_GO, 1, 1.12f);
		if (m->id == MG_CHRONO && vph == CH_COURSE) son(S_GO, .8f, 1);
		if (m->id == MG_TREMPLIN && vph == TR_COURSE) { son(S_BIP, .8f, 1.5f); vs = 0; }
		if (m->id == MG_ESCALIER && vph == ESC_REVELE) son(h >= 0 && m->coince[h] ? S_BLOQUE : S_MARCHE, .9f, 1); }
	if (m->id == MG_TREMPLIN && m->phase == TR_COURSE && h >= 0 && vs == 0 && (m->appui[h] >= 0 || (int)(m->t - m->depart) > m->cible)) { vs = 1; son(m->appui[h] >= 0 && m->appui[h] <= m->cible ? S_SAUT : S_CHUTE, .9f, 1); }
	if (m->id == MG_CHRONO && m->phase == CH_COURSE) { int s = (m->t - m->depart) / 1000; if (s != vs && s <= 3) { vs = s; son(S_TIC, .7f, 1); } }
	if (m->id == MG_GOBELETS && m->phase == GOB_MELANGE) { int e = (m->t - m->depart) / m->msEch; if (e != vech && e < m->nEch) { vech = e; son(S_GLISSE, .7f, .9f + e % 3 * .1f); } }
	if (m->id == MG_TAUPES && m->taupeId != vtaupe) { vtaupe = m->taupeId; son(S_TAUPE, .35f, .9f + vtaupe % 4 * .08f); }
}
static void clavier(int quoi) {               // clavier de la console : prénom, adresse du serveur, code PIN
	SwkbdState k; char b[96] = ""; bool pin = quoi == 2; swkbdInit(&k, pin ? SWKBD_TYPE_NUMPAD : quoi ? SWKBD_TYPE_QWERTY : SWKBD_TYPE_NORMAL, 2, pin ? 4 : quoi ? 90 : NOM_MAX - 1);
	swkbdSetHintText(&k, pin ? "Code PIN de ton profil" : quoi ? "rzparty.fr" : "Ton prénom"); if (!pin) swkbdSetInitialText(&k, quoi ? J.serveur : nomEdit); if (pin) swkbdSetPasswordMode(&k, SWKBD_PASSWORD_HIDE_DELAY);
	swkbdSetButton(&k, SWKBD_BUTTON_LEFT, "Annuler", false); swkbdSetButton(&k, SWKBD_BUTTON_RIGHT, "OK", true); swkbdSetValidation(&k, pin ? SWKBD_FIXEDLEN : SWKBD_NOTEMPTY_NOTBLANK, 0, 0);
	if (swkbdInputText(&k, b, sizeof b) != SWKBD_BUTTON_RIGHT || !b[0]) return;
	if (pin) ligneConfirme(b); else if (!quoi) snprintf(nomEdit, sizeof nomEdit, "%s", b);
	else if (strcmp(b, J.serveur)) { snprintf(J.serveur, sizeof J.serveur, "%s", b); memset(J.jeton, 0, sizeof J.jeton); jetonsEcrit(); }        // un jeton ne vaut que pour son serveur
}
void ecranAvant(void) { if (alea == 1) alea = (uint32_t)svcGetSystemTick() | 1; if (P.alea == 1) P.alea = alea ^ 0x5bd1e995; if (saisie) { if (saisie == 1 || saisie == 10 || saisie == 20) { clavier(saisie / 10); saisie = 0; } else saisie--; } ligneSuit(); ambiance(); }
void ecranBas(void) {
	switch (ecran) { case A_TITRE: titreBas(); break; case A_SALON: salonBas(true); break; case A_AJOUT: ajoutBas(); break; case A_FICHE: ficheBas(); break; case A_EDIT: editBas(); break; case A_MINIS: minisBas(); break; case A_RECORDS: recordsBas(); break; case A_PARTIE: partieBas(); break; case A_LIGNE: ligneBas(); break; }
	bandeauInfo();
}
