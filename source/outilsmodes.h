// Petites fonctions communes aux modes. À inclure après avoir défini rien d'autre : ALEA, T et TOUS y sont.
#pragma once
#include "moteur.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ALEA (&P->alea)
#define T (&P->tb)
#define TOUS(i) for (int i = 0; i < P->n; i++)
#define DIRE(...) snprintf(T->texte, sizeof T->texte, __VA_ARGS__)
#define F_ static inline __attribute__((unused))
F_ int humains(const Partie *P) { int n = 0; TOUS(i) n += !P->j[i].bot; return n; }
F_ bool partage(const Partie *P) { return !P->reseau && !P->enLigne && humains(P) > 1; }           // plusieurs joueurs sur une seule console
F_ void phase(Partie *P, int ph, uint32_t dure) { P->etape = ET_TABLE; P->finEtape = 0; T->phase = ph; T->pas++; T->debut = P->t; T->fin = dure ? P->t + dure : 0; T->secret = false; }
F_ uint32_t delai(const Partie *P, int i, uint32_t humain, uint32_t bot) { return P->j[i].bot ? bot : P->reseau ? humain : 0; }      // sur une seule console, on a tout son temps
F_ uint32_t tousMasque(const Partie *P) { return (1u << P->n) - 1; }
F_ int devant(const Partie *P, int i) { int n = 0; TOUS(k) n += P->participe[k] && P->place[k] < P->place[i]; return n; }      // combien sont strictement devant lui
F_ void gagnants(Partie *P, bool petit) { int m = 0; TOUS(i) if (!i || (petit ? P->j[i].score < m : P->j[i].score > m)) m = P->j[i].score; TOUS(i) P->gagnant[i] = P->j[i].score == m; partiePodium(P); }
F_ void melange(uint32_t *g, uint8_t *l, int n) { for (int i = n - 1; i > 0; i--) { int k = entier(g, 0, i); uint8_t t = l[i]; l[i] = l[k]; l[k] = t; } }
F_ void botPlusTard(Partie *P, int i, uint32_t dans, int v) { T->botA[i] = P->t + dans + 1; T->botV[i] = v; }
F_ int suivantHumain(const Partie *P, int i) { for (i++; i < P->n; i++) if (!P->j[i].bot) return i; return -1; }
F_ void demandeA(Partie *P, int i) { T->aQui = i; T->pas++; T->secret = i >= 0; }                  // passer la console à quelqu'un pour une réponse secrète
F_ bool aBot(Partie *P, int i) { if (!T->botA[i] || P->t < T->botA[i]) return false; T->botA[i] = 0; return true; }
F_ bool presse(const Partie *P) { return !P->reseau && !P->enLigne && humains(P) < 2; }             // un seul humain : les bots ne traînent pas
F_ void remplit(uint8_t *l, int n) { for (int i = 0; i < n; i++) l[i] = i; }
F_ void ordreDuMini(Partie *P, uint8_t *o) { uint8_t av[MAXJ]; int n = 0; memcpy(av, o, sizeof av); melange(ALEA, av, P->n); for (int pl = 0; pl < MAXJ; pl++) for (int k = 0; k < P->n; k++) if (P->place[av[k]] == pl) o[n++] = av[k]; }
F_ bool seulGagne(const Partie *P, int s) { float m = 0; int n = 0; TOUS(k) if (k != s && P->participe[k]) { m += P->place[k]; n++; } return n && P->place[s] < m / n; }
