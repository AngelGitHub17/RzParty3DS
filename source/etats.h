// Données et états des douze modes de la 0.5 : Bombe à mots, Test d'amitié, L'intrus, Trios, Bateau, Baratin, Gribouillis, Cris, Cache-cache (modes2.c),
// Tour du monde (voyage.c), Île aux défis (ile.c), Grande Kermesse (kermesse.c). Inclus par moteur.h. Une seule zone à la fois sert : Partie.x (union).
#pragma once
#define NB_CATS 12
#define NB_DILEMMES 32
#define NB_QUI 12
#define NB_FAITS 45
#define NB_DESSINS 173
#define NB_CROQUIS 38
#define NB_GLOBE 61
#define NB_DEST 12
#define NB_STANDS 28
#define NB_CARTES 14
typedef struct { const char *nom, *mots[20]; } CategorieMots; extern const CategorieMots CATEGORIES[NB_CATS];
typedef struct { const char *texte, *a, *b; } Dilemme; extern const Dilemme DILEMMES[NB_DILEMMES]; extern const char *QUI_DE_NOUS[NB_QUI];
typedef struct { const char *texte, *vrai, *aussi, *faux[7]; } Fait; extern const Fait FAITS[NB_FAITS];
typedef struct { uint16_t n; const uint8_t *p; } Croquis; extern const Croquis CROQUIS[NB_CROQUIS]; extern const char *MOTS_DESSIN[NB_DESSINS];
typedef struct { uint8_t genre; int8_t dest; uint8_t nv, v[4]; int16_t x, y; } CaseG; extern const CaseG GLOBE[NB_GLOBE];
typedef struct { const char *nom, *photos[3]; } Destination; extern const Destination DESTINATIONS[NB_DEST];
typedef struct { uint8_t genre; int8_t allee; int16_t prix; const char *nom; } CaseK; extern const CaseK STANDS[NB_STANDS]; extern const char *ALLEES[6]; extern const uint32_t COUL_ALLEE[6];
typedef struct { uint8_t effet; int16_t v; const char *texte; } CarteK; extern const CarteK CARTES_K[NB_CARTES];

// Un texte écrit par un joueur : mot, mensonge ou proposition
#define TEXTE 64
// Dessin : suite de points ; (255, couleur | épaisseur << 4) commence un trait, sinon x de 0 à 200 et y de 0 à 150
#define ENCRE_MAX 1500
typedef struct { uint16_t n; uint8_t p[ENCRE_MAX][2]; } Encre;

enum { MT_JOUE, MT_BOUM };
typedef struct { uint8_t ordre[MAXJ], cats[NB_CATS]; int cat, nDits; char mot[TEXTE], dits[24][24]; int8_t votes[MAXJ]; bool attente, parle, deja; } EtatMots;
enum { AM_INTRO, AM_REPOND, AM_REVELE, AM_FINAL };
typedef struct { uint8_t dil[NB_DILEMMES], qui[NB_QUI], accord[MAXJ][MAXJ]; bool estQui; int question, poses; float gout[MAXJ]; char texte[96], a[24], b[24]; } EtatAmitie;
enum { IN_BRIEF, IN_VOTE, IN_REVELE };
typedef struct { uint8_t ordre[MAXJ], gains[MAXJ]; int tricheur; bool jeSuis; } EtatIntrus;
enum { TO_INTRO, TO_PREND, TO_PAUSE, TO_SCORE };
#define JOKER 6
typedef struct { Avatar av; uint8_t coul; bool cache, pris; } Perso3;             // coul : 0 à 5, JOKER, ou 255 si elle est cachée
typedef struct { Perso3 p[MAXJ][6], c[MAXJ]; int nc, rang, dernier, dCase, dCentre; uint8_t ordre[MAXJ], lignes[MAXJ], points[MAXJ]; } EtatTrios;
enum { BA_INTRO, BA_POSE, BA_PAUSE, BA_VENT, BA_FIN };
typedef struct { Avatar av; uint8_t verge, taille, par; int8_t place; } Marin;
typedef struct { Marin m[24], file[MAXJ]; int n, nf; uint8_t verges[24]; float derive, vent, penche; bool gagne; } EtatBateau;
enum { BR_ECRIT, BR_VOTE, BR_REVELE };
#define OPTIONS 12
typedef struct { uint8_t faits[NB_FAITS]; int fait, n, mien; char phrase[128], menti[MAXJ][TEXTE]; struct { char texte[TEXTE]; bool vrai; uint8_t auteurs; } o[OPTIONS]; uint8_t fini, gains[MAXJ]; } EtatBaratin;      // fini : qui a déjà répondu
enum { DE_CHOIX, DE_DESSINE, DE_REVELE };
typedef struct { uint8_t file[MAXJ * 3], mots[NB_DESSINS], croquis[NB_CROQUIS]; int nFile, iMot, iCro, sketch; char choix[3][28], mot[28], masque[40]; uint8_t trouve, points[MAXJ], prime; uint32_t montre; struct { uint8_t qui; char t[28]; } props[6]; int nProps; Encre e; } EtatDessin;
enum { CR_ATTEND, CR_POSE, CR_ECOUTE, CR_PRIS };
typedef struct { int8_t sons[MAXJ]; int cible, qui, sur; bool ok; uint8_t bloques; } EtatCris;
enum { CC_ATTEND, CC_INTRO, CC_CACHE, CC_CHERCHE, CC_BILAN };
typedef struct { uint8_t ordre[MAXJ], consoles, caches; int8_t trouve[MAXJ]; int no, cacheur, nTrouves, total; bool gagne; uint32_t debut; } EtatCache;
// Tour du monde
enum { VO_INTRO, VO_CARTE, VO_REVELE, VO_CASE, VO_ROUE, VO_BOUGE, VO_AVION, VO_BATEAU, VO_BOUTIQUE, VO_SUPER, VO_DIT };
enum { GK_DEPART, GK_DEST, GK_BOUTIQUE, GK_AEROPORT, GK_PORT, GK_GARE, GK_BOULOT, GK_SURPRISE, GK_SEUL };
enum { CT_TRAIN, CT_TAXI, CT_HELICO, CT_AVION, CT_MONTGOL, CT_SUPER };
typedef struct { uint8_t genre, v; } CarteT; typedef struct { const char *nom; int prix; const char *aide; } InfoCarte; extern const InfoCarte CARTES_T[6];
typedef struct {
	uint8_t pos[MAXJ], ordre[MAXJ], nMain[MAXJ], nPhotos[MAXJ], photos[MAXJ][24], prises[36], rangee[5]; CarteT main[MAXJ][4], offre[3]; int pieces[MAXJ];
	struct { uint8_t c, photo; } une[3]; int nUne, rang, prol, but, seul, pas, nOpt, frais, fente, roue, tours; uint8_t opt[NB_GLOBE], chemins[NB_GLOBE][8], nCh[NB_GLOBE], chemin[10]; int nChemin, suite, photo; bool finit; char dit[64];
} EtatVoyage;
// Île aux défis
enum { IL_INTRO, IL_LANCE, IL_DES, IL_BOUGE, IL_DEFI, IL_ROULE, IL_RESULTAT, IL_CHEMIN, IL_DUEL, IL_EFFET, IL_FINI };
enum { ID_DEPART, ID_VIDE, ID_P4, ID_P5, ID_P6, ID_M4, ID_TORNADE, ID_OVNI, ID_SEUL, ID_DUEL, ID_DINO, ID_BLEUE, ID_ROUGE, ID_ERUPTION, ID_CRANE, NB_ID };
#define SOMMET 72
typedef struct { const char *nom, *aide; uint32_t coul; } InfoIle; extern const InfoIle CASES_ILE[NB_ID];
typedef struct { int apres; const char *nom; } Defi; extern const Defi DEFIS_ILE[6]; extern const uint8_t VOLCAN[10];
typedef struct { uint8_t c[SOMMET], pos[MAXJ], bonus[MAXJ], pointe[MAXJ], ordre[MAXJ]; int8_t volcan[MAXJ]; int rang, eruption, but, reste, defi, faut, de, choix, casse, apres; int8_t ok; uint8_t std, bon, bonMax, plus, depart; bool dragon; } EtatIle;      // depart : case d'où part le déplacement en cours (animation)
int ileDefi(int c); 
// Grande Kermesse
enum { KE_INTRO, KE_LANCE, KE_DES, KE_BOUGE, KE_ACHAT, KE_AGRANDIT, KE_RACHAT, KE_DUEL, KE_ENCHERE, KE_ADJUGE, KE_CARTE, KE_EFFET, KE_FINI };
enum { SK_ENTREE, SK_STAND, SK_TRAIN, SK_SURPRISE, SK_DUEL, SK_TAXE, SK_LABY, SK_FONTAINE, SK_CLOWN };
typedef struct {
	int8_t proprio[NB_STANDS], perdu[MAXJ]; uint8_t niveau[NB_STANDS], pos[MAXJ], plan[MAXJ], ordre[MAXJ], paquet[NB_CARTES]; int caisse[MAXJ], pot, rang, joue, but, reste, sens, c, prix, mise[MAXJ], min, gagnant, carte, nPaquet, doubles, apres, paieDe, paieA, paie, paieNo; uint8_t de[2], depart; bool rejoue; } EtatKermesse;
int kPrixPlus(int c); int kValeur(const EtatKermesse *k, int c); int kLoyer(const EtatKermesse *k, int c); bool kAllee(const EtatKermesse *k, int c, int i); int kFortune(const EtatKermesse *k, int i); int kRachat(const EtatKermesse *k, int c); bool kPeutPlus(const EtatKermesse *k, int c, int i); extern const char *NIVEAUX_K[4];

typedef union { EtatMots mots; EtatAmitie am; EtatIntrus in; EtatTrios tr; EtatBateau ba; EtatBaratin br; EtatDessin de; EtatCris cr; EtatCache ca; EtatVoyage vo; EtatIle il; EtatKermesse ke; } Etats;

// Soirée : plusieurs modes à la suite, avec un classement général
#define ETAPES 6
typedef struct { bool actif, comptee, finie, courte; uint8_t n, etape, modes[ETAPES]; int points[MAXJ], gains[MAXJ]; uint8_t avant[48]; uint8_t regle, vies, cible, mode, equipes; } Soiree;
// Réglages du Plateau : longueur 0 à 4 (30, 45, 60, 80, 100) ou personnalisé
typedef struct { uint8_t perso, detours, avance, recul, pieces, fois, mise, objets, chaque, limite; bool des, final, doubles, varie; uint8_t cases, poids[8]; } ReglesPlateau;
