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
	 NB_FORMES = 4, NB_YEUX = 7, NB_BOUCHES = 7, NB_CHAPEAUX = 10, NB_EXTRAS = 6, NB_MOTIFS = 4 };

typedef enum { MG_DEGAINE, MG_CALCUL, MG_TAUPES, MG_CHRONO, MG_ESCALIER, MG_COULEURS, MG_GOBELETS, MG_TREMPLIN, NB_MG } MiniId;
typedef enum { FACILE, MOYEN, DIFFICILE } Difficulte;
typedef enum { EQUILIBRE, AGRESSIF, PRECIS, GLITCH, NB_PERSOS } Perso;
typedef enum { REGLE_VIES, REGLE_SCORE } Regle;
typedef enum { ET_REGLES, ET_PASSE, ET_DECOMPTE, ET_JEU, ET_RESULTATS, ET_PODIUM } Etape;

typedef struct { const char *nom, *regles, *commandes; } FicheMini;
extern const FicheMini FICHES[NB_MG];
extern const char *NOMS_BOTS[NB_PERSOS][4];
extern const char *NOMS_PERSOS[NB_PERSOS];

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
enum { TR_PRET, TR_COURSE, TR_RESULTAT };

#define TROUS 9
#define MARCHES 12
#define MAXTAUPES 8
#define TAUPES_ID 160
typedef struct { bool on; int id, trou; bool doree; uint32_t de, a, tape[MAXJ]; } Taupe;
typedef struct { char texte[40]; int reponse; bool fois; } Question;
typedef struct { uint8_t mot, encre, choix[4]; } Couleurs;

typedef struct {
	int id, phase, tour;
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
	// Gobelets
	int gobelets, nEch, msEch, balle, reponse; uint8_t ech[12][2]; int8_t gOk[MAXJ][4]; uint32_t gT[MAXJ][4];
} Mini;

typedef struct {
	Joueur j[MAXJ]; int n;
	Regle regle; int viesDepart, cible; Difficulte diff; bool choisis[NB_MG];
	int manche; Etape etape; uint32_t t, finEtape;
	int dernierMini; Mini m;
	bool participe[MAXJ];
	int humains[MAXJ], nHum, passe;     // un passage par humain quand on se partage la console
	int place[MAXJ];                    // 0 = premier de la manche ; -1 = n'a pas joué
	int gain[MAXJ]; bool sorti[MAXJ];   // vie perdue (-1) ou points gagnés ; éliminé à cette manche
	bool gagnant[MAXJ]; int rang[MAXJ]; // podium
	uint32_t alea;
	// valeurs de la manche pour les records
	bool record[MAXJ];
	// en ligne : la partie suit le serveur (voir ligne.c), le moteur ne décide plus de rien
	bool enLigne; int moi;              // moi : ma place dans j, ou -1
} Partie;
static inline uint32_t reste(uint32_t fin, uint32_t t) { return fin > t ? fin - t : 0; }

float hasard(uint32_t *g);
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

float gobeletX(const Mini *m, int gobelet, float *z);    // position pendant le mélange
int tremplinMetres(int t, int rampe);
#define TREMPLIN_MARGE 1200
extern const char *NOMS_COULEURS[5];
// Durées (ms)
enum { D_DECOMPTE = 3000, D_CALCUL = 35000, D_COULEURS = 35000, D_TAUPES = 30000, D_CHRONO_VISIBLE = 3000 };
