// Lecture de JSON, sans dépendance : le texte est découpé sur place, les nœuds sont rangés dans un tableau réutilisé.
#pragma once
#include <stdbool.h>
typedef enum { JS_NUL, JS_FAUX, JS_VRAI, JS_NOMBRE, JS_TEXTE, JS_LISTE, JS_OBJET } JsType;
typedef struct { JsType type; const char *cle, *txt; double num; int fils, suiv; } Js;
const Js *jsLis(char *texte);                          // modifie le texte ; NULL si invalide. Valable jusqu'au prochain appel.
const Js *jsCle(const Js *o, const char *cle);         // tous acceptent NULL : on peut enchaîner sans vérifier
const Js *jsFils(const Js *o);
const Js *jsSuiv(const Js *n);
double jsNum(const Js *n, double defaut);
bool jsVrai(const Js *n);
const char *jsTxt(const Js *n);                        // "" si ce n'est pas un texte
int jsTaille(const Js *n);
void jsEchappe(char *dest, int taille, const char *s); // ajoute les guillemets
