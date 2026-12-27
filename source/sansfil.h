// Radio locale entre consoles (service UDS) : cherche, crée ou rejoint un salon, puis fait passer les paquets de partage.c.
#pragma once
#include "partage.h"
enum { V_RIEN, V_CHERCHE, V_CREE, V_REJOINT };
#define MAXSALONS 8
typedef struct { char nom[NOM_MAX * 4]; uint8_t nb, enPartie, proto; int i; } SalonSF;
typedef struct { int veut; bool relie, occupe; char erreur[140]; SalonSF salons[MAXSALONS]; int nSalons; bool cherche; char nomHote[NOM_MAX * 4]; } SansFil;     // cherche : au moins une recherche terminée
extern SansFil SF; extern Partage G;
void sfCherche(void); void sfCree(const char *nom, Avatar av, int profil); void sfRejoint(int salon, const char *nom, Avatar av, int profil);
void sfQuitte(void);                    // coupe tout
void sfMaj(uint32_t ms); void sfFin(void);
