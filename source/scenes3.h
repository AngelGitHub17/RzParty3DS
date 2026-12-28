// Décor de « Plateau » : le plateau en 3D, construit une fois par partie. Morceau de scenes.c.
static Maille mCourse; static uint32_t courseVue; static int courseNc;
static const uint32_t CASE_COUL[10] = {0xF2E0B6, 0x2F7BEF, 0xF0483E, 0x9257E8, 0xF25FA8, 0x18BDBD, 0x2DB866, 0xFF8A1F, 0xFFFFFF, 0xFFC83D};
static void signe(int t) {                       // le petit objet posé sur la case
	fBord(true); switch (t) {
		case CA_BONUS: fCouleur(0xFFFFFF); fBoite(.5f, .1f, .16f); fBoite(.16f, .1f, .5f); break; case CA_MALUS: fCouleur(0xFFFFFF); fBoite(.5f, .1f, .17f); break;
		case CA_PIEGE: fCouleur(0xE9D8FF); for (int i = 0; i < 4; i++) ICI(i & 1 ? .2f : -.2f, .12f, i & 2 ? .2f : -.2f) fCone(.12f, .3f, 5); break;
		case CA_BOUTIQUE: fCouleur(0xFFF6E8); ICI(0, .28f, -.62f) fBoite(.8f, .7f, .4f); for (int i = -2; i <= 2; i++) { fCouleur(i & 1 ? 0xFFFFFF : 0xF0483E); ICI(i * .19f, .72f, -.5f) { fTourneX(.45f); fBoite(.19f, .06f, .6f); } } break;
		case CA_OVNI: fCouleur(0xC9D3E0); ICI(0, 1.25f, -.55f) { ICI(0, 0, 0) { fEchelle(1, .3f, 1); fSphere(.45f, 12, 7); } fCouleur(0x9FE0FF); ICI(0, .12f, 0) fSphere(.2f, 9, 6); } break;
		case CA_DUEL: fCouleur(0xF4F6FB); for (int k = -1; k <= 1; k += 2) ICI(0, .06f, 0) { fTourneY(k * .8f); fBoite(.1f, .08f, .8f); } break;
		case CA_EVENEMENT: fCouleur(0xFFC83D); ICI(0, .24f, -.6f) fBoite(.42f, .42f, .42f); fCouleur(0xF0483E); ICI(0, .24f, -.6f) fBoite(.44f, .44f, .1f); fCouleur(0xFFFFFF); ICI(0, .04f, 0) fSphere(.13f, 8, 5); break;
	} fBord(false);
}
static void courseMaille(void) {
	const Plateau *l = &P.pl; if (!l->nc || (courseVue == l->graine && courseNc == l->nc && mCourse.v)) return; fLibere(&mCourse); courseVue = l->graine; courseNc = l->nc; float mx = 0, mz = 0; for (int i = 0; i < l->nc; i++) { if (l->c[i].x / 100.f > mx) mx = l->c[i].x / 100.f; if (l->c[i].z / 100.f > mz) mz = l->c[i].z / 100.f; }
	fDebut(); sol(-14, -mz - 16, mx + 14, 8, 0, 0x8ED84F); fUni(true); for (int i = 0; i < l->nc; i++) for (int k = 0; k < l->c[i].nb; k++) { const CaseP *a = &l->c[i], *b = &l->c[a->suiv[k]]; float x = a->x / 100.f, z = -a->z / 100.f, dx = b->x / 100.f - x, dz = -b->z / 100.f - z; fCouleur(a->det || b->det ? 0xD9A8E8 : 0xE9D8A4); ICI(x + dx / 2, .03f, z + dz / 2) { fTourneY(atan2f(-dz, dx)); fBoite(hypotf(dx, dz), .06f, .34f); } } fUni(false);
	for (int i = 0; i < l->nc; i++) { const CaseP *c = &l->c[i]; ICI(c->x / 100.f, 0, -c->z / 100.f) { bool bt = c->type >= CA_DEPART; fBord(true); fCouleur(CASE_COUL[c->type % 10]); ICI(0, .08f, 0) fCylindre(bt ? .82f : c->det ? .46f : .6f, bt ? .86f : c->det ? .5f : .64f, .16f, bt ? 16 : 11, true); ICI(0, .17f, 0) signe(c->type); } }
	const CaseP *f = &l->c[l->fin]; ICI(f->x / 100.f, 0, -f->z / 100.f) { fBord(true); fCouleur(0xF4F6FB); for (int k = -1; k <= 1; k += 2) ICI(k * 1.05f, 1.3f, 0) fCylindre(.1f, .12f, 2.6f, 8, false); fCouleur(0xF0483E); ICI(0, 2.5f, 0) fBoite(2.4f, .55f, .2f); fCouleur(SOLEIL); for (int i = -2; i <= 2; i++) ICI(i * .42f, 2.5f, .12f) fSphere(.12f, 8, 5); fBord(false); }
	uint32_t g = l->graine | 1; for (int e = 0; e < 130; e++) { float x = -8 + hasard(&g) * (mx + 16), z = -(-3 + hasard(&g) * (mz + 10)), d = 99; for (int i = 0; i < l->nc; i++) { float q = hypotf(l->c[i].x / 100.f - x, -l->c[i].z / 100.f - z); if (q < d) d = q; } if (d < 1.5f) continue; if (e % 3 == 2) fleur(x, 0, z, e & 1 ? 0xF45FAE : 0xFFFFFF); else if (x < -3 || x > mx + 3 || z < -mz - 2.5f) (e & 1 ? arbre : sapin)(x, 0, z, 1 + hasard(&g) * .6f); }
	mCourse = fFin();
}
static void caseXZ(int i, float *x, float *z) { const CaseP *c = &P.pl.c[i % CASES]; *x = c->x / 100.f; *z = -c->z / 100.f; }
static void courseMaj(Camera *c, float dt) {
	const Plateau *l = &P.pl; const Table *t = &P.tb; courseMaille(); static float fx, fz; float cx = 0, cz = 0; int q = t->vedette; static int depuis[MAXJ], but[MAXJ];
	for (int i = 0; i < P.n; i++) {
		int de = l->pos[i], nb = 0, k = 0; float x, z, y = .17f; if (i == q && t->phase == PL_BOUGE && l->nChemin) { float u = (P.t - t->debut) / 330.f; int s = (int)u; if (s >= l->nChemin) { caseXZ(l->chemin[l->nChemin - 1], &x, &z); } else { float x0, z0, x1, z1, f = u - s; caseXZ(s ? l->chemin[s - 1] : depuis[i], &x0, &z0); caseXZ(l->chemin[s], &x1, &z1); x = x0 + (x1 - x0) * f; z = z0 + (z1 - z0) * f; y += sinf(f * PI_F) * .75f; pi[i].tr = atan2f(x1 - x0, z1 - z0); } va(i, x, y, z, pi[i].tr); pi[i].x = x; pi[i].y = y; pi[i].z = z; }
		else { if (t->phase != PL_BOUGE) depuis[i] = de; caseXZ(de, &x, &z); for (int o = 0; o < P.n; o++) if (l->pos[o] == de && o != q) { k += o < i; nb++; } if (nb + (q >= 0 && l->pos[q] == de && i != q) > 1 && i != q) { float a = k * 2 * PI_F / nb; x += cosf(a) * .55f; z += sinf(a) * .5f; } va(i, x, y, z, i == q ? 0 : .2f); }
		pi[i].tt = i == q ? .82f : .62f; if (i == q || (q < 0 && l->ordre[0] == i)) { cx = x; cz = z; } (void)but; }
	if (tSc == 0) { fx = cx; fz = cz; } float k = fminf(1, dt * 4); fx += (cx - fx) * k; fz += (cz - fz) * k; float r = t->phase == PL_CHOIX || q < 0 ? 1.35f : 1; *c = (Camera){fx, 4.6f * r, fz + 6.6f * r, fx, .3f, fz - 1.1f, 42};
}
static void courseDessine(void) {
	C3D_Mtx q = pose(0, 0, 0, 0, 1); rMaille(&mCourse, &q, 0xFFFFFF, 1, .022f); const Plateau *l = &P.pl; if (P.tb.phase == PL_CHOIX && P.tb.vedette >= 0) { const CaseP *c = &l->c[l->pos[P.tb.vedette]]; for (int k = 0; k < 2; k++) { float x, z; caseXZ(c->suiv[k], &x, &z); q = pose(x, 1.35f + .15f * sinf(temps * 6), z, temps * 2, .9f); Mtx_RotateX(&q, PI_F, true); rMaille(&mFlamme, &q, k ? 0xD36BFF : 0xFFFFFF, 1, 0); } }
}
