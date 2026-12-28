// Jeu en ligne : parle le protocole de rzparty.fr et range l'état reçu dans une Partie, que l'écran affiche comme d'habitude.
// C pur : se teste sur PC contre un vrai serveur (tests/enligne.c).
#pragma once
#include "moteur.h"

typedef enum { LG_RIEN, LG_CONNEXION, LG_SALON, LG_PARTIE, LG_REPRISE } EtatLigne;
typedef enum { RL_RIEN, RL_CHERCHE, RL_CONFIRME, RL_PIN, RL_FAIT, RL_ERREUR } EtatRelie;   // relier un personnage à un profil du site
#define JETON 72
typedef struct {
	EtatLigne etat;
	char erreur[140], info[140];        // info : message passager du serveur
	uint32_t infoA;
	char code[8], mode[20], nomMini[40], regles[400];
	bool chef, compatible, autre, connu;       // compatible : tout ce que le chef a choisi existe sur 3DS ; autre : on joue quelque chose qui n'y est pas encore
	char nomChef[NOM_MAX * 4];
	bool pretA[MAXJ], absent[MAXJ];
	EtatRelie relie; char jeton[JETON], pin[8];
} Ligne;
extern Ligne LG;
extern const char *IDS[NB_MG];

void ligneDebut(Partie *P);
void ligneCree(const char *serveur, const char *nom, const char *jeton);
void ligneRejoint(const char *serveur, const char *nom, const char *jeton, const char *code);
void ligneQuitte(void);                 // quitte le salon et coupe la liaison
void ligneMaj(uint32_t ms);             // à appeler à chaque image, avec l'heure locale en millisecondes

void lignePret(void);                   // règles lues
void ligneJoue(int v);                  // même valeur que partieJoue
void ligneBot(int perso); void ligneRetire(int i);
void ligneReglages(void);               // envoie les réglages rangés dans P (chef)
void ligneLance(void); void ligneRejoue(void); void ligneSalon(void);

void ligneEcrit(const char *s); void ligneEncre(int k, int pts); void ligneSoiree(int n, const uint8_t *modes, bool courte); void ligneSoireeSuite(void);
void ligneRelie(const char *serveur, const char *nom, const Avatar *a);   // cherche le profil, ou le crée
void ligneConfirme(const char *pin);    // « oui, c'est moi », avec le code PIN s'il en faut un
void ligneEnvoieAvatar(const char *serveur, const char *jeton, const Avatar *a);
