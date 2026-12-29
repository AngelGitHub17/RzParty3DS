// Moteur de partie de RzParty 3DS : règles, bots et mini-jeux. C pur, sans rien de la 3DS :
// il se teste sur PC (make test) et servira tel quel au jeu en sans-fil local.
// Règles reprises de RzParty 0.24 (packages/server et packages/minigames).
#pragma once
#include <stdbool.h>
#include <stdint.h>

#define MAXJ 8
#define NOM_MAX 13

typedef struct { uint8_t corps, accent, forme, yeux, bouche, chapeau, extra, motif; } Avatar;
enum { NB_COULEURS = 13, LIBRE = 13,        // LIBRE + n : couleur sur mesure n (joueurs en ligne)
	 NB_FORMES = 4, NB_YEUX = 7, NB_BOUCHES = 7, NB_CHAPEAUX = 16, NB_EXTRAS = 8, NB_MOTIFS = 4,
	 CHAPEAUX_LIBRES = 10, EXTRAS_LIBRES = 6 };        // les suivants se débloquent avec les succès (succes.c)

typedef enum { MG_DEGAINE, MG_CALCUL, MG_TAUPES, MG_CHRONO, MG_ESCALIER, MG_COULEURS, MG_GOBELETS, MG_TREMPLIN,
	MG_LABYRINTHE, MG_COUPDOEIL, MG_VAETVIENT, MG_BANDITS, MG_LIANE, MG_PHOTO, MG_RESSORT, MG_CADEAUX,
	MG_AIGUILLAGES, MG_ALUNISSAGE, MG_ARTIFICE, MG_BAGUETTE, MG_BALLONS, MG_BOMBE, MG_CHAMBOULE, MG_ESCARGOTS, MG_GLACES, MG_HAIES, MG_MEMOIRE, MG_MOUTON,
	MG_OMBRES, MG_PAIRES, MG_PAS, MG_PENALTY, MG_PERLES, MG_PIRATAGE, MG_PUZZLE, MG_TRESOR, MG_TRI, MG_VISAGE, MG_ZAPPEUR, NB_MG } MiniId;
typedef enum { FACILE, MOYEN, DIFFICILE } Difficulte;
typedef enum { EQUILIBRE, AGRESSIF, PRECIS, GLITCH, NB_PERSOS } Perso;
typedef enum { REGLE_VIES, REGLE_SCORE } Regle;
typedef enum { ET_REGLES, ET_PASSE, ET_DECOMPTE, ET_JEU, ET_RESULTATS, ET_PODIUM, ET_TABLE } Etape;        // ET_TABLE : tout ce qui se passe entre les mini-jeux (modes.c)
typedef enum { MO_SURVIE, MO_LIBRE, MO_BATAILLE, MO_SOLO, MO_DEFIS, MO_ROUE, MO_PAIRES, MO_LOTO, MO_QUIZ, MO_TICTAC, MO_PLATEAU,
	MO_MOTS, MO_AMITIE, MO_INTRUS, MO_TRIOS, MO_BATEAU, MO_BARATIN, MO_DESSIN, MO_CRIS, MO_CACHE, MO_VOYAGE, MO_ILE, MO_KERMESSE, NB_MODES } Mode;

typedef struct { const char *nom, *regles, *commandes; } FicheMini;
extern const FicheMini FICHES[NB_MG];
extern const char *NOMS_BOTS[NB_PERSOS][4];
extern const char *NOMS_PERSOS[NB_PERSOS];

enum { SEUL, HOTE, INVITE };           // Partie.reseau
typedef struct {
	char nom[NOM_MAX * 4];
	Avatar av;
	bool bot, elimine;
	uint8_t perso;
	int8_t profil;          // numéro du profil de la console, ou -1
	int vies, score;
} Joueur;

// ───── Mini-jeux ─────
enum { DEG_ATTENTE, DEG_GO, DEG_FIN };
enum { DEG_RIEN, DEG_TEMPS, DEG_FAUX, DEG_RATE };
enum { CH_PRET, CH_COURSE, CH_RESULTAT };
enum { ESC_CACHE, ESC_CHOIX, ESC_REVELE };
enum { GOB_MONTRE, GOB_MELANGE, GOB_CHOIX, GOB_REVELE };
enum { TR_PRET, TR_COURSE, TR_RESULTAT };          // Tremplin, Liane, Photo et Ressort
enum { CO_MONTRE, CO_REPOND, CO_REVELE };            // Coup d'œil et Va-et-vient
enum { VERS_HAUT, VERS_DROITE, VERS_BAS, VERS_GAUCHE };   // le bit 1 << sens est ouvert dans une case du labyrinthe
#define LAB 9
#define FENETRES 8
#define CADEAUX 14
typedef struct { uint8_t genre, x, y, coul, taille; } Forme;                    // x, y : pourcentages ; taille : centièmes
typedef struct { int16_t b[CADEAUX + 1][2]; int8_t nb; bool fini, tombe; uint32_t nait; } Tour;   // b : bords en dixièmes ; nb : cadeaux posés

#define TROUS 9
#define MARCHES 12
#define MAXTAUPES 8
#define TAUPES_ID 160
typedef struct { bool on; int id, trou; bool doree; uint8_t genre; uint32_t de, a, tape[MAXJ]; } Taupe;
// ── Jeux de jeux2.c ──
enum { J_AVANT, J_JEU, J_APRES };                    // montrer ou se préparer, jouer, révéler
#define MAXACT 100
#define PAS_MS 20
#define SUPPORT 24                                   // choses des Ombres chinoises
typedef struct { float x, v, e; uint16_t pas, rate, act[MAXACT]; uint8_t nAct, lu; bool marche; uint32_t airFin, fini; } Course;     // Haies : x en m ; Alunissage : x = altitude, e = carburant
typedef struct { bool on; int id; uint8_t x; int8_t coul; uint32_t de; } Ballon;                                                     // coul -1 : doré
#define MAXBAL 20
typedef struct { uint8_t gauche[3][2], choix[4][3][2]; int8_t bon; } Carte;                                                           // forme, couleur
enum { MEM_COULEURS, MEM_FORMES, MEM_DISPARU, MEM_CHIFFRES };
typedef struct { char texte[40]; int reponse; bool fois; } Question;
typedef struct { uint8_t mot, encre, choix[4]; } Couleurs;

typedef struct {
	int id, phase, tour, phase0;
	uint32_t t, finPhase, fin;          // t : temps écoulé depuis le début de la manche (ms)
	bool fini, joue[MAXJ];              // joue : participe à ce passage
	double pts[MAXJ], dep[MAXJ];        // classement : le plus de points, puis le plus petit départage
	uint32_t botA[MAXJ]; int botV[MAXJ]; bool botPret[MAXJ];
	int score[MAXJ];                    // score affiché
	uint32_t flashA[MAXJ]; int8_t flash[MAXJ];   // dernier verdict : 1 juste, -1 faux
	// Dégaine !
	uint32_t goA; uint8_t dGenre[MAXJ][3]; int dMs[MAXJ][3];
	// Calcul express, Couleurs piégées
	int index[MAXJ]; uint32_t bloque[MAXJ]; Question q; int qIndex; Couleurs c;
	uint32_t graine;
	// Tape-taupe
	Taupe taupes[MAXTAUPES]; int taupeId; uint32_t prochaine; uint8_t tapee[MAXJ][TAUPES_ID];
	// Chrono, Tremplin
	int cible; uint32_t depart; int appui[MAXJ]; int total[MAXJ]; int essai[MAXJ], essaiMin[MAXJ];   // essaiMin : plus petit écart au Chrono
	// Escalier
	int hauteur[MAXJ], choix[MAXJ]; bool coince[MAXJ]; int aQui;
	// Liane, Photo, Ressort
	float f0, accel; int pic, large, nFaux; int16_t faux[6][2];
	// Labyrinthe
	uint8_t cases[LAB * LAB], dist[LAB * LAB], px[MAXJ], py[MAXJ]; uint32_t arrive[MAXJ], pas[MAXJ]; int nArr;
	// Coup d'œil, Va-et-vient
	Forme formes[32]; int nFormes, demande, depart0, nMouv, mouv; bool sort; uint32_t mouvA; int dedans;
	// Tour de cadeaux
	Tour tours[MAXJ];
	// jeux2.c : suite = câblage, commande, suite à retenir, coffres, code, cartes... ; mien = ce que chacun a saisi
	uint8_t suite[20], mien[MAXJ][16], props[4]; int nSuite; int8_t nMien[MAXJ], verdict[MAXJ]; int nBon, rec[MAXJ], tms[MAXJ];
	uint8_t paquet[SUPPORT]; int variante, trou, cols, rangs, incline; bool miroir;
	Course cou[MAXJ]; float haies[12]; int nHaies;
	Ballon bal[MAXBAL]; uint32_t change; int ancienne;
	char mot[8], lettres[8]; int porteur, versQui, victime, chaleur; uint32_t boum, meche;
	uint16_t essais[MAXJ][10]; Carte carte; int serie[8], nSerie; Avatar foule[12]; int8_t gardien[MAXJ];
	// Gobelets
	int gobelets, nEch, msEch, balle, reponse; uint8_t ech[12][2]; int8_t gOk[MAXJ][4]; uint32_t gT[MAXJ][4];
} Mini;

// ───── Modes : ce qui se joue entre les mini-jeux ─────
#define VISAGES 24
enum { RO_TOUR, RO_LANCE, RO_TOURNE, RO_RESULTAT, RO_DUEL, RO_JEU, RO_CHANCE };
enum { PA_ANNONCE, PA_RETOURNE, PA_MONTRE };
enum { LO_GRILLES, LO_TIRAGE, LO_MINIJEU, LO_CASE, LO_FIN };
enum { QU_CACHE, QU_REPOND, QU_REVELE };
enum { TI_JOUE, TI_BOUM };
enum { TA_FIL, TA_SYMBOLE, TA_COMPTE, TA_MAINTIENS, TA_ORDRE };
typedef struct {
	int phase, pas, tour, aQui, moteur;                 // pas : change à chaque étape ; aQui : qui doit jouer (-1 : tout le monde ou personne)
	uint32_t debut, fin;                                // fin 0 : on attend le joueur
	uint32_t botA[MAXJ]; int botV[MAXJ];
	int valeur, val2, serie, reussis; int8_t verdict;   // corde, banque, cœurs... ; verdict : dernière manche, 1 réussie, -1 ratée
	bool secret; uint8_t rev; int8_t refus; uint32_t refusA; int refusDe;      // secret : on passe la console à aQui ; rev : l'état a changé sans changer d'étape ; refus : texte refusé
	uint8_t equipe[MAXJ]; int8_t choix[MAXJ]; uint8_t bonus[MAXJ], joues[NB_MG];
	int segment, lances, options[3], nOpt, chance, bataille, seul, adv; bool finale; char texte[240];       // roue
	Avatar pers[VISAGES]; int8_t trouve[VISAGES], ret[2]; uint8_t bouge[VISAGES], mem[VISAGES]; int nRet, coeurs;      // paires
	uint8_t grille[MAXJ][16], sac[34]; uint16_t coche[MAXJ]; int nSac, tire; uint32_t sortis; uint8_t aChoisir;         // loto
	uint8_t questions[30]; int question, vedette;       // quiz
	int tache, cible; uint8_t elem[8]; int nElem, chaleur; uint32_t boum, meche, glisse;                                // tic-tac
} Table;
typedef struct { const char *nom, *accroche, *etapes[3]; int choix[5]; const char *unite; } FicheMode; extern const FicheMode MODES[NB_MODES];
typedef struct { uint8_t genre; int16_t v; const char *nom; uint32_t coul; } Case;
enum { RG_GAIN, RG_PERTE, RG_MOITIE, RG_BANQUE, RG_MULTI, RG_BATAILLE, RG_SEUL, RG_DUEL, RG_CHANCE };
// Plateau (plateau.c)
#define CASES 180
#define TRACE 170
#define CHEMIN 24
enum { CA_VIDE, CA_BONUS, CA_MALUS, CA_PIEGE, CA_BOUTIQUE, CA_OVNI, CA_DUEL, CA_EVENEMENT, CA_DEPART, CA_ARRIVEE };
enum { PL_TOUR, PL_LANCE, PL_ROULE, PL_TOTAL, PL_BOUGE, PL_CHOIX, PL_BOUTIQUE, PL_DUEL, PL_EFFET };
typedef struct { uint8_t type, suiv[2], nb, det; int16_t x, z; } CaseP;              // x, z : centièmes ; det : détour
typedef struct {
	CaseP c[CASES]; int nc, fin, nf; uint8_t fo[6][5]; uint32_t graine; uint16_t dist[CASES];      // fo : embranchement, première case du détour, retour, longueurs
	uint8_t pos[MAXJ], ordre[MAXJ], bonus[MAXJ], obj[MAXJ][4], saute[MAXJ], trace[MAXJ][TRACE]; int nTrace[MAXJ];      // bonus : faces du dé bonus ; obj : numéros d'OBJETS
	int rang, but, nDes, reste, total, pipe, utilise, vue, brouille, effet, grise, compte, nChemin; uint8_t face[3], genre[3], val[3], sort[3], chemin[CHEMIN]; bool defi;
} Plateau;
typedef struct { const char *nom; int prix; const char *aide; } Objet; extern const Objet OBJETS[5];
#include "etats.h"
#define PASSER -9                                       // le joueur ne veut pas attendre la suite

typedef struct {
	Joueur j[MAXJ]; int n;
	Mode mode; uint8_t opt[NB_MODES]; Difficulte niveau; Table tb; Plateau pl; Etats x; int8_t tricheur; bool perdu;      // opt : 0 à 2, la longueur choisie ; niveau : celui des bots en ce moment
	Regle regle; int viesDepart, cible; Difficulte diff; bool choisis[NB_MG];
	int manche; Etape etape; uint32_t t, finEtape;
	int dernierMini; Mini m;
	bool participe[MAXJ];
	int humains[MAXJ], nHum, passe;     // un passage par humain quand on se partage la console
	int place[MAXJ];                    // 0 = premier de la manche ; -1 = n'a pas joué
	int gain[MAXJ]; bool sorti[MAXJ];   // vie perdue (-1) ou points gagnés ; éliminé à cette manche
	bool gagnant[MAXJ]; int rang[MAXJ]; // podium
	uint32_t alea; Soiree so; uint8_t equipes; ReglesPlateau rp;      // tricheur : l'intrus pendant son mini-jeu ; perdu : tout le monde a perdu (Bateau) ; equipes : 0, 2, 3 ou 4 (Plateau)
	// valeurs de la manche pour les records
	bool record[MAXJ];
	// en ligne : la partie suit le serveur (voir ligne.c), le moteur ne décide plus de rien
	bool enLigne; int moi;              // moi : ma place dans j, ou -1
	// à plusieurs consoles en sans-fil : l'hôte fait tourner le moteur, les autres affichent ce qu'il envoie (partage.c)
	uint8_t reseau; bool pret[MAXJ];
} Partie;
static inline uint32_t reste(uint32_t fin, uint32_t t) { return fin > t ? fin - t : 0; }

float hasard(uint32_t *g); float gauss(uint32_t *g, float moy, float ecart);
typedef struct { float vitesse, adresse, chaos; } Talent; Talent talent(const Partie *P, int i);
int entier(uint32_t *g, int min, int max);
Avatar avatarHasard(uint32_t *g);

void partieRangs(Partie *P);            // rang du podium, d'après gagnant et score
void partieReglages(Partie *P);                          // réglages par défaut
int  partieAjoute(Partie *P, const char *nom, Avatar av, bool bot, int perso, int profil);
void partieRetire(Partie *P, int i);
void partieAjouteBot(Partie *P);
void partieLance(Partie *P, uint32_t graine);
void partieAvance(Partie *P, uint32_t dt);
void partieSuite(Partie *P);                             // bouton « continuer » (règles, passage, résultats)
void partieFinRapide(Partie *P);                         // plus d'humain en jeu : joue la fin d'un coup
int  partieHumain(const Partie *P);                      // joueur qui tient la console, ou -1
int  partieHumainsEnVie(const Partie *P);
void partieJoue(Partie *P, int joueur, int valeur);      // action du joueur dans le mini-jeu

void partieJoueA(Partie *P, int joueur, int valeur, int mesure);   // même chose, avec le temps mesuré sur la console du joueur
void partiePret(Partie *P, int joueur);
void partieDevientBot(Partie *P, int joueur);            // joueur parti : un bot le remplace
void partieVue(Partie *P);                               // recalcule ce qui dépend du joueur local (sa question)
void labDistances(Mini *m);                               // cases jusqu'à la sortie
bool labPasse(Mini *m, int joueur, int sens);            // un pas ; faux s'il y a un mur
bool minuteur(int mini);                                 // mini-jeux « un seul appui au bon moment »
int pointsAppui(const Mini *m, int t);                   // t < 0 : pas d'appui
void partieMini(Partie *P, uint32_t qui, int id);        // lance un mini-jeu pour ces joueurs (id -1 : au hasard)
void partieEtape(Partie *P, Etape e, uint32_t dans); void partiePodium(Partie *P);
// modes.c
void tableDebut(Partie *P); void tableTick(Partie *P); void tableJoue(Partie *P, int i, int v); void tableResultat(Partie *P); void tableSuite(Partie *P);
int tableHumain(const Partie *P); const char *modeManque(const Partie *P); int modeOption(const Partie *P);
const Case *roueCases(int phase, int *n); int rouePhase(const Partie *P); extern const char *CHANCES[3]; bool ligneFaite(uint16_t coche, int *manque);
void plateauDebut(Partie *P); void plateauTick(Partie *P); void plateauJoue(Partie *P, int i, int v); void plateauResultat(Partie *P); void plateauSuite(Partie *P); void plateauCompte(Plateau *l);
typedef struct { const char *texte, *rep[4]; } QuestionAmis; extern const QuestionAmis QUESTIONS[30];
bool tacheOk(const Table *t, int v); int defisMulti(int serie);        // en dixièmes
float lianeAngle(int t, int periode); float ressortHaut(const Mini *m, float t); float sourire(const Mini *m, int t);
int dureeAppui(const Mini *m);
int cadeauCentre(int k, int t);                          // en dixièmes
// jeux2.c
typedef struct { void (*debut)(Partie *P); void (*tick)(Partie *P); void (*joue)(Partie *P, int i, int v); } Jeu2;
extern const Jeu2 JEUX2[NB_MG];                          // vide pour les jeux de moteur.c
bool ensemble(int mini);                                 // tout le monde joue le même passage, même à plusieurs sur une console
void vue2(Partie *P, int joueur);
bool appuiSomme(int mini);                               // les trois essais s'additionnent
float viseur(const Mini *m, int t); int boitesTombees(const Mini *m, int t); float fuseeHaut(const Mini *m, int t);
float jauge(int t);                                      // Tirs au but : 0 à 1 et retour
int marques(const uint8_t *code, int essai, int k);      // Piratage : 2 bien placé, 1 ailleurs, 0 absent
void courseRecoit(Mini *m, int i, const uint16_t *actes, int n); void courseSuit(Mini *m, int i); void courseAjoute(Mini *m, int i);
#define COURSE 120
#define TOTAL_LUNE 60.f
#define VITE 5.f
#define ESCARGOT 70
typedef struct { const char *nom; float v; } Part; extern const Part PARTS[11];
extern const char *STATIONS[8], *CHAINES[8], *PARFUMS[6];
enum { BUT = 1, ARRET, DESSUS, RATE };
float gobeletX(const Mini *m, int gobelet, float *z);    // position pendant le mélange
int tremplinMetres(int t, int rampe);
#define TREMPLIN_MARGE 1200
extern const char *NOMS_COULEURS[5];
// Durées (ms)
enum { D_DECOMPTE = 3000, D_CALCUL = 35000, D_COULEURS = 35000, D_TAUPES = 30000, D_LAB = 45000, D_CADEAUX = 55000, D_BALLONS = 30000, D_PERLES = 30000, D_PAIRES = 60000, D_PIRATAGE = 60000, D_PUZZLE = 40000, D_TRI = 40000, D_ESCARGOTS = 26000, D_HAIES = 32000, D_LUNE = 32000, D_CHRONO_VISIBLE = 3000 };

// modes2.c, voyage.c, ile.c, kermesse.c, soiree.c : les modes de la 0.5
typedef struct { void (*debut)(Partie *P); void (*tick)(Partie *P); void (*joue)(Partie *P, int i, int v); void (*resultat)(Partie *P); void (*suite)(Partie *P); } ModeX; extern const ModeX MODEX[NB_MODES];
enum { RF_RIEN, RF_VRAI, RF_DEJA, RF_PRESQUE, RF_MOT };                   // pourquoi un texte est refusé
void tableEcrit(Partie *P, int i, const char *s);                           // texte envoyé par un joueur
void tableEncre(Partie *P, int i, int k, int pts);                          // morceau de dessin : au rang k, deux points (4 octets) ; k = -1 : ne garder que pts éléments
bool encrePlus(Encre *e, int a, int b); int encreAnnule(const Encre *e);     // annule : combien garder pour enlever le dernier trait
void normalise(const char *s, char *d, int n); bool memeReponse(const char *a, const char *b); int jugeMot(const char *prop, const char *mot);      // 2 juste, 1 presque, 0 non
void masqueMot(const char *mot, uint32_t montre, char *d, int n);
int amitieTaux(const Partie *P, int a, int b); bool modePassable(const Partie *P); bool astuce(const Partie *P, int h, char *b, int n);
float couple(int verge, int taille, int place); bool placeLibre(const EtatBateau *b, int verge, int place); int trioLignes(const Perso3 *p); extern const uint8_t TRIO_COULEURS[7];
extern const char *BETES[8]; int globeVoisins(int de, int pas, uint8_t opt[], uint8_t chemins[][8], uint8_t nCh[]); int globeDist(int a, int b); void nomCarte(CarteT c, char *b, int n);
#define SONNERIE 10000
// soirée
extern const uint8_t SOIREE_POINTS[8]; bool soireeMode(int m); bool modeJouable(const Partie *P, int m); void soireeCompose(Partie *P, int n, uint32_t graine); void soireeLance(Partie *P, uint32_t graine); void soireeCompte(Partie *P); bool soireeSuite(Partie *P, uint32_t graine); void soireeFin(Partie *P); void soireeRangs(const Partie *P, int *rang);
int plateauLongueur(const Partie *P); void plateauPerso(ReglesPlateau *r); bool memeEquipe(const Partie *P, int a, int b); extern const char *EQUIPES[4]; extern const uint32_t COUL_EQUIPE[4];
