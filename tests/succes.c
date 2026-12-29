// Les succès : objectifs atteints une seule fois, pièces verrouillées, même liste que le site (donnée en argument : « id|nom|but|cible » par ligne).
#include "../source/succes.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(int n, char **v) {
	Compteurs c = {0}; int ex = 0, ch = 0; uint32_t g = 5;
	for (int k = 0; k < NB_SUCCES; k++) { assert(!succesValeur(&c, 0, 0, k)); assert(!SUCCES[k].cadeau == !(SUCCES[k].chapeau | SUCCES[k].extra)); ex += !!SUCCES[k].extra; ch += !!SUCCES[k].chapeau; }
	assert(ch == NB_CHAPEAUX - CHAPEAUX_LIBRES && ex == NB_EXTRAS - EXTRAS_LIBRES);
	for (int i = 0; i < NB_CHAPEAUX; i++) assert(succesPorte(NULL, false, i) == (i < CHAPEAUX_LIBRES)); for (int i = 0; i < NB_EXTRAS; i++) assert(succesPorte(&c, true, i) == (i < EXTRAS_LIBRES));
	for (int i = 0; i < 4000; i++) { Avatar a = avatarHasard(&g); assert(a.chapeau < CHAPEAUX_LIBRES && a.extra < EXTRAS_LIBRES); }
	for (int i = 0; i < 10; i++) succesManche(&c, i, true);
	assert(succesPartie(&c, 1, 1, MO_QUIZ, true, 0) == (1u << 0 | 1u << 3 | 1u << 9)); assert(succesPartie(&c, 2, 2, MO_QUIZ, true, 0) == 0); assert(succesPorte(&c, false, 10) && !succesPorte(&c, false, 11));
	assert(succesPartie(&c, 3, 3, MO_MOTS, true, 2) == (1u << 6 | 1u << 13 | 1u << 15)); assert(succesPartie(&c, 4, 3, MO_ROUE, false, 0) == 0 && !c.serie && c.record == 3);
	uint32_t tout = c.faits; for (int i = 0; i < 60; i++) { succesManche(&c, i % NB_MG, true); succesManche(&c, i % NB_MG, true); uint32_t f = succesPartie(&c, 5 + i, 5 + i, i % NB_MODES, true, 1); assert(!(f & tout)); tout |= f; } assert(tout == (1u << NB_SUCCES) - 1);
	if (n > 1) { FILE *f = fopen(v[1], "r"); char l[200], a[200]; int k = 0; assert(f); while (fgets(l, sizeof l, f)) { l[strcspn(l, "\n")] = 0; assert(k < NB_SUCCES); snprintf(a, sizeof a, "%s|%s|%d|%s", SUCCES[k].nom, SUCCES[k].but, SUCCES[k].cible, SUCCES[k].cadeau ? SUCCES[k].cadeau : ""); if (strcmp(a, l)) { printf("Différence avec le site : %s / %s\n", a, l); return 1; } k++; } assert(k == NB_SUCCES); puts("Succès : même liste que le site."); }
	puts("Succès : tout est bon."); return 0;
}
