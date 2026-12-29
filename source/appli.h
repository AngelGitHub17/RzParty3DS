// État de l'application, partagé entre les écrans, la 3D, les sons et la sauvegarde.
#pragma once
#include "rendu.h"
#include "ligne.h"
#include "sansfil.h"
#include "icones.h"

typedef enum { A_TITRE, A_SALON, A_AJOUT, A_FICHE, A_EDIT, A_MINIS, A_RECORDS, A_PARTIE, A_LIGNE, A_SANSFIL, A_MODES, A_SOIREE, A_PLATEAU, A_SUCCES } Ecran;
#define MAXPROFILS 8
typedef struct { char nom[NOM_MAX * 4]; Avatar av; uint16_t parties, victoires; } Profil;
typedef struct { char nom[NOM_MAX * 4]; int32_t v; } Record;
typedef struct {
	uint32_t marque; int32_t nProfils; Profil p[MAXPROFILS]; Record r[96];                  // de la place d'avance : ajouter un jeu ou un mode ne change pas le fichier
	uint8_t musique, bruits, regle, vies, cible, diff, choisis[96], mode, opt[48]; int32_t defis; char defisNoms[NOM_MAX * 4]; uint8_t reserve[256];
} Sauvegarde;

extern Sauvegarde S;
extern Partie P;
extern Ecran ecran;
static inline bool distant(void) { return P.enLigne || P.reseau; }                          // chacun sa console
extern float temps;                     // secondes depuis le lancement
extern int fiche;                       // joueur ou profil ouvert
extern Avatar avEdit;
extern bool pause_, demo;

// ── Sauvegarde ──
void sauveLit(void); void sauveEcrit(void);
// Le jeu en ligne a son propre fichier : le personnage choisi, l'adresse du serveur, et un jeton par personnage relié au site.
typedef struct { uint32_t marque; int32_t moi; char serveur[96]; char jeton[MAXPROFILS][JETON]; } Jetons;
extern Jetons J;
#define SERVEUR "rzparty.fr"
void jetonsEcrit(void);
// ecrans6.c : les succès
void succesNeuf(int profil); void succesResultats(void); void succesPodium(void); void succesHaut(void); void succesBas(int profil, bool retour); void editPieces(bool extra, uint8_t *v, int profil); void editNettoie(int profil);
bool recordMieux(int mini, int v, int ancien);
void recordTexte(int mini, int v, char *b, int n);

// ── Sons ──
enum { S_CLIC, S_VALIDE, S_RETOUR, S_JUSTE, S_FAUX, S_BIP, S_GO, S_TAPE, S_VIDE, S_DORE, S_TAUPE, S_SAUT, S_CHUTE, S_GLISSE, S_MARCHE, S_BLOQUE, S_TIC, S_MANCHE, S_COEUR, S_BRAVO, S_DECLIC, S_PLOUF, S_PAS, S_BETE, S_CLOCHE = S_BETE + 8, NB_SONS };
enum { M_AUCUNE = -1, M_MENU, M_JEU, M_PODIUM, NB_MUS };
void sonInit(void); void sonFin(void); void sonMaj(float dt);
void son(int s, float vol, float ton);
void musique(int m, float vol);

// ── Interface 2D ──
typedef struct { u32 bas, tenu; bool pose, doigt, leve; float x, y; } Entree;
extern Entree E;
void uiInit(void); void uiDebut(void); void uiFin(void);
void texte(float x, float y, float px, uint32_t c, int al, const char *f, ...);         // al : 0 gauche, 1 centre, 2 droite
void texteL(float x, float y, float px, uint32_t c, float larg, const char *s);         // avec retours à la ligne
void titre(float x, float y, float px, uint32_t c, int al, const char *f, ...);         // gras, contour encre
const char *autour(const char *nom);
float largeur(float px, const char *s);
void rect(float x, float y, float l, float h, uint32_t c, int a);
void arrondi(float x, float y, float l, float h, float r, uint32_t c);
void ovale(float x, float y, float z, float l, float h, u32 k); void disque2(float x, float y, float z, float r, u32 k);
void carte(float x, float y, float l, float h, uint32_t c);                              // panneau avec une tranche en dessous
void tete(float x, float y, float r, const Avatar *a, bool gris);
void portrait(float x, float y, float r, const Avatar *a);                                // tout le personnage : forme, chapeau, yeux...
void coeur(float x, float y, float s, uint32_t c);
void icone(int id, float cx, float cy, float t);                                            // t : largeur voulue
void iconeOmbre(int id, float cx, float cy, float t, float angle, bool miroir, uint32_t c);
void trait(float x0, float y0, float x1, float y1, float e, uint32_t c);
void coche(float x, float y, float s, uint32_t c);
enum { B_NORMAL = 0, B_RAPIDE = 1, B_MORT = 2, B_MUET = 4, B_CHOISI = 8, B_SANSFOC = 16 };               // rapide : dès que le stylet touche
bool bouton(float x, float y, float l, float h, const char *t, float px, uint32_t c, int opt);
bool zone(float x, float y, float l, float h, int opt, bool *enfonce);                   // bouton invisible (sensible au focus)
bool uiFocus(void);                                                                       // la croix pilote les boutons
#define BLANC 0xFFFFFF
#define VERT 0x2DB866
#define ROUGE 0xF0483E
#define SOLEIL 0xFFC83D
#define DOUX 0x56627F
#define NUAGE 0xEEF7FF
#define CIEL 0xCDEBFF

// ── Scènes de l'écran du haut ──
extern const uint32_t COUL_MINI[NB_MG];
void scInit(void); void scFin(void);
void scMaj(float dt);
void scDessine(float iod);
void scPar_dessus(void);                                                                  // textes et scores par-dessus la 3D
void scOublie(void);                                                                      // les avatars ont changé
void secondes(char *b, int n, int ms);                                                    // « 5,50 s »

// ── Écran du bas ──
void ecranAvant(void);                 // avant l'image : clavier, musique, bruitages, records
void ecranBas(void);

// ── Pièces de ecrans.c réutilisées par ecrans2.c et les modes ──
void barre(uint32_t r, uint32_t total, uint32_t c); bool grosBouton(const char *t, uint32_t c, bool actif); void rienAFaire(const char *s); void joue(int h, int v); void fond(void); void entete(const char *t);
bool bas2(int h);                       // écran du bas d'un jeu de jeux2.c ; faux si ce n'en est pas un
void haut2(int h); void pastille2(int i, char *b, int n); void bandeau(const char *s, uint32_t c);
extern float couteau;                   // Coupe juste : position du couteau (0 à 1)
void panneau(float x, float y, float l, float h, uint32_t c);                             // cadre plein sur l'écran du haut

// ── Modes (ecrans3.c) ──
extern const uint32_t COUL_MODE[NB_MODES];
void tableBas(int h); void tableHaut(int h); void modesBas(void); void modesHaut(void); void modeChange(void); void modeQuitte(void);
void modeScore(int i, char *b, int n); void scoresHaut(void); Avatar cache(Avatar a);
// ecrans4.c et ecrans5.c : les modes de la 0.5, la Soirée, les réglages du Plateau
void passeBas(void); void tableBas2(int h); bool tableHaut2(int h); void tableBas3(int h); bool tableHaut3(int h); void sonsTable2(int h, bool neuf); void soireeBas(void); void soireeHaut(void); void soireePodiumBas(bool chef, const char *nomChef); void plateauReglesBas(void); void encrePrepare(void); void astuceBas(int h); extern bool nouvelleSoiree;
void lanceSoiree(void); void etapeSoiree(void);              // ecrans.c
