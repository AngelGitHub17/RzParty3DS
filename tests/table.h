// Façon de jouer d'un humain simulé entre les mini-jeux (tous les modes). Attend p (Partie), h, g (hasard) et TABLE(v).
static int tableIdee(const Partie *p, int h, uint32_t *g) {        // -99 : rien à faire
	const Table *t = &p->tb; bool moi = t->aQui == h; if (h < 0) return -99;
	switch (p->mode) {
		case MO_LIBRE: return moi ? entier(g, -1, NB_MG - 1) : -99; case MO_ROUE: return !moi ? -99 : t->phase == RO_LANCE ? 0 : t->phase == RO_DUEL ? entier(g, 0, p->n - 1) : t->phase == RO_JEU ? entier(g, 0, 2) : -99;
		case MO_PAIRES: return moi && t->phase == PA_RETOURNE ? entier(g, 0, VISAGES - 1) : -99; case MO_LOTO: return t->phase == LO_GRILLES ? t->choix[h] < 0 ? entier(g, 0, MAXJ - 1) : -99 : t->phase == LO_TIRAGE && t->tire >= 0 ? entier(g, 0, 15) : t->phase == LO_CASE && t->aChoisir >> h & 1 ? entier(g, 0, 15) : -99;
		case MO_QUIZ: return t->phase == QU_CACHE ? 0 : t->phase == QU_REPOND && t->choix[h] < 0 ? entier(g, 0, 3) : -99; case MO_TICTAC: return !moi || t->phase != TI_JOUE ? -99 : hasard(g) < .15f ? 77 : t->tache == TA_MAINTIENS ? 2500 : t->cible; case MO_PLATEAU: if (!moi) return -99; if (t->phase == PL_LANCE) { int o = p->pl.obj[h][0]; return o && !p->pl.utilise && hasard(g) < .5f ? o == 1 ? 20 + entier(g, 1, 6) : o : 0; } return t->phase == PL_CHOIX ? p->pl.c[p->pl.pos[h]].suiv[entier(g, 0, 1)] : t->phase == PL_BOUTIQUE ? entier(g, 0, 4) : t->phase == PL_DUEL ? entier(g, 0, p->n - 1) : -99; default: return PASSER;
	}
}
