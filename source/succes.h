// Succès : mêmes objectifs et mêmes récompenses que le site (packages/shared/src/succes.ts), dans le même ordre. C pur.
#pragma once
#include "moteur.h"
#define NB_SUCCES 16
// Ce qu'un personnage a fait, 24 octets, rangé dans la réserve de la sauvegarde (Sauvegarde.reserve + 64). Ne pas changer sa forme.
typedef struct __attribute__((packed)) { uint16_t manches; uint8_t serie, record, soirees, gagnees; uint32_t modes; uint64_t minis; uint32_t faits; uint16_t libre; } Compteurs;
_Static_assert(sizeof(Compteurs) == 24 && NB_MG <= 64 && NB_MODES <= 32, "la sauvegarde changerait de forme");
enum { SU_PARTIES, SU_VICTOIRES, SU_SERIE, SU_MANCHES, SU_MINIS, SU_MODES, SU_SOIREES, SU_SOIREES_G };
typedef struct { const char *nom, *but; uint8_t compte, cible, chapeau, extra; const char *cadeau; } Succes;      // chapeau, extra : la récompense (0 : rien)
extern const Succes SUCCES[NB_SUCCES];
int succesValeur(const Compteurs *c, int parties, int victoires, int k);
void succesManche(Compteurs *c, int mini, bool gagne);
uint32_t succesPartie(Compteurs *c, int parties, int victoires, int mode, bool gagne, int soiree);      // soiree : 0 non, 1 finie, 2 gagnée ; renvoie les nouveaux succès
int succesPour(bool extra, int valeur);                 // succès qui débloque cette pièce, ou -1
bool succesPorte(const Compteurs *c, bool extra, int valeur);      // c NULL : nouveau personnage
