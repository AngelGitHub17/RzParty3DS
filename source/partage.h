// Partie à plusieurs consoles en sans-fil. L'hôte fait tourner le moteur et envoie l'état ; les invités l'affichent et envoient leurs actions.
// C pur : le transport est dehors (sansfil.c sur 3DS, un réseau simulé avec pertes dans tests/partage.c).
#pragma once
#include "moteur.h"

#define PROTO 4                         // à augmenter dès que Partie, Mini ou les paquets changent
#define NOEUDS 17                       // numéros de console : 1 = l'hôte
#define TOUS 0xFFFF
#define PAQUET 1400                     // une trame sans fil fait 1478 octets au plus
#define FILE_ACT 32
typedef struct { uint16_t num; uint8_t genre, manche, tour, index; int16_t v; int32_t t; } Act;
typedef struct {
	Partie *P; bool actif, hote, enPartie; int noeud; void (*envoie)(int vers, const void *d, int n);
	char nom[NOM_MAX * 4]; Avatar av; int profil; uint32_t session;
	uint8_t noeuds[MAXJ];               // console de chaque joueur, 0 pour un bot
	uint32_t ms, dernierEnvoi, vu[NOEUDS]; uint16_t seq; bool presse;
	// hôte
	char texte[MAXJ][TEXTE + 4]; uint16_t fait[NOEUDS]; uint32_t sessions[NOEUDS]; uint32_t signe;
	// invité
	Act file[FILE_ACT]; int nFile; uint16_t numero; bool recu, refuse, ferme; int32_t dec; uint32_t goVu; int goTour;
	uint8_t tampon[8 * PAQUET]; uint16_t seqT; uint8_t recus, nPar; int fin; 
} Partage;

void partageHote(Partage *g, Partie *P, const char *nom, Avatar av, int profil, void (*envoie)(int, const void *, int));
void partageInvite(Partage *g, Partie *P, int noeud, uint32_t session, const char *nom, Avatar av, int profil, void (*envoie)(int, const void *, int));
void partageArrete(Partage *g);
void partageMaj(Partage *g, uint32_t dt);                       // à chaque image ; chez l'hôte, après partieAvance
void partageRecoit(Partage *g, int de, const void *d, int n);
void partageParti(Partage *g, int noeud);                       // l'hôte apprend qu'une console est partie
void partageLance(Partage *g, uint32_t graine); void partageSalon(Partage *g);
void partageJoue(Partage *g, int v); void partagePret(Partage *g);
void partageEcrit(Partage *g, const char *s); void partageEncre(Partage *g, int k, int pts);     // un texte, un morceau de dessin
void partageAdieu(Partage *g);                                  // l'hôte prévient qu'il ferme
uint32_t partageSilence(const Partage *g);                      // invité : millisecondes sans nouvelle de l'hôte
int serre(const uint8_t *s, int n, uint8_t *d, int max); int desserre(const uint8_t *s, int n, uint8_t *d, int max);
