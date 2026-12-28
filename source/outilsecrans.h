// Petites fonctions communes aux écrans des modes (ecrans3.c, ecrans4.c, ecrans5.c).
#pragma once
#include "appli.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define T (&P.tb)
#define F_ static inline __attribute__((unused))
F_ const char *nom(int i) { return i >= 0 && i < P.n ? P.j[i].nom : "?"; }
F_ bool boutonA(float x, float y, float l, float h, const char *t, float px, uint32_t c, int o) { float w = largeur(px, t); if (w > l - 10) px *= (l - 10) / w; return bouton(x, y, l, h, t, px, c, o); }
F_ void texteA(float x, float y, float px, uint32_t c, int al, float l, const char *t) { float w = largeur(px, t); if (w > l) { y += px * (1 - l / w) * .5f; px *= l / w; } texte(x, y, px, c, al, "%s", t); }
F_ bool continuer(void) { return modePassable(&P) && (bouton(60, 202, 200, 34, "Continuer", 17, VERT, 0) || (!uiFocus() && (E.bas & (KEY_A | KEY_START)))); }
F_ void compte(void) { if (T->fin) { float r = T->fin > T->debut ? (float)reste(T->fin, P.t) / (T->fin - T->debut) : 0; arrondi(8, 31, 304, 6, 3, BLANC); if (r > .02f) arrondi(8, 31, 304 * fminf(1, r), 6, 3, COUL_MODE[P.mode]); } }
F_ int secondesReste(void) { return T->fin ? (reste(T->fin, P.t) + 999) / 1000 : 0; }
F_ int lignesDe(float px, const char *s, float l) { return (int)ceilf(largeur(px, s) / (l * .93f)); }
F_ void texteC(float y, float px, uint32_t c, float l, float h, const char *s) { while (px > 11 && lignesDe(px, s, l) * px * 1.12f > h) px -= 1; if (lignesDe(px, s, l) <= 1) texte(160, y + (h - px * 1.12f) / 2, px, c, 1, "%s", s); else texteL(160 - l / 2, y + fmaxf(0, (h - lignesDe(px, s, l) * px * 1.12f) / 2), px, c, l, s); }      // au milieu de l'écran du bas, sur plusieurs lignes s'il le faut
F_ int quiRepond(void) { if (distant()) return P.moi; int n = 0, h = -1; for (int i = 0; i < P.n; i++) if (!P.j[i].bot) { n++; h = i; } return n == 1 ? h : -1; }      // -1 : plusieurs personnes autour de la console
int choixJoueur(uint32_t qui, float y, float h);         // grille de prénoms ; renvoie celui qu'on touche, ou -1
bool clavierBas(float y, char *txt, int max, const char *ok);      // clavier français tactile ; vrai quand on valide
void champ(float x, float y, float l, float h, const char *txt);
void ecrit(int h, const char *s);
void phrase(float y, float h);                           // « Untel fait 5 », en haut, à partir de T->texte
void bandeauDuTour(void);
