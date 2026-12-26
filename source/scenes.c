// Écran du haut : décors 3D, avatars animés et textes par-dessus.
#include "appli.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

const uint32_t COUL_MINI[NB_MG] = {0xF0483E, 0x2F7BEF, 0x5DB52E, 0x18A9BD, 0x9257E8, 0xF45FAE, 0xFF8A1F, 0x4FA3F0};
enum { SC_ILE, SC_EDIT, SC_PLATEAU, SC_JARDIN, SC_ESCALIER, SC_GOBELETS, SC_TREMPLIN, SC_PODIUM, NB_SC };
static Maille mCiel, mIle, mNuage, mScene, mBord, mPilier, mFeu, mJardin, mTaupe, mCouloir, mTable, mGobelet, mBalle, mTremplin, mPodium, mSocle, mTotem;
static int scene = -1; static Camera cam, camV; static float tSc;

typedef struct { Maille m, dodo; Avatar av; uint32_t c1, c2; bool bot, pret; float x, y, z, ry, tx, ty, tz, tr, saut, penche, taille, tt; uint32_t vuFlash; bool dort, vu; } Pion;
static Pion pi[MAXJ], pe; static int nPi;
static const Avatar FIGURANTS[4] = {{7, 2, 0, 0, 0, 1, 0, 1}, {0, 2, 3, 1, 1, 2, 0, 0}, {4, 8, 1, 5, 0, 3, 0, 3}, {9, 5, 2, 0, 5, 8, 4, 0}};   // sur l'île tant que personne ne joue

#define ICI(x, y, z) for (int _u = (fSauve(), fPlace(x, y, z), 1); _u; _u = (fRend(), 0))
static void arbre(float x, float y, float z, float s) { ICI(x, y, z) { fEchelle(s, s, s); fCouleur(0x9A6542); ICI(0, .3f, 0) fCylindre(.10f, .14f, .6f, 7, false); fBord(true); fCouleur(0x4FAE35); ICI(0, .95f, 0) fSphere(.52f, 10, 7); fCouleur(0x67C746); ICI(.28f, 1.25f, .1f) fSphere(.34f, 9, 6); fBord(false); } }
static void sapin(float x, float y, float z, float s) { ICI(x, y, z) { fEchelle(s, s, s); fCouleur(0x9A6542); ICI(0, .15f, 0) fCylindre(.08f, .1f, .3f, 6, false); fBord(true); fCouleur(0x2DB866); ICI(0, .6f, 0) fCone(.45f, .75f, 9); ICI(0, 1.05f, 0) fCone(.33f, .65f, 9); fBord(false); fCouleur(0xFFFFFF); ICI(0, 1.29f, 0) fCone(.115f, .20f, 9); } }
static void fleur(float x, float y, float z, uint32_t c) { ICI(x, y, z) { fUni(true); fCouleur(c); for (int i = 0; i < 5; i++) { float a = i * 1.2566f; ICI(cosf(a) * .07f, .05f, sinf(a) * .07f) { fEchelle(1, .5f, 1); fSphere(.05f, 5, 4); } } fCouleur(SOLEIL); ICI(0, .07f, 0) fSphere(.045f, 5, 4); fUni(false); } }

void scInit(void) {
	static const float B[7] = {-1.2f, -.12f, 0, .12f, .30f, .62f, 1.4f}; static const uint32_t C[7] = {0xCDEBFF, 0xCDEBFF, 0xC4E7FF, 0xA5DAFC, 0x7FC8F7, 0x5EB8F2, 0x5EB8F2};
	fDebut(); fUni(true); for (int i = 0; i < 6; i++) for (int s = 0; s < 16; s++) { float a = s * PI_F / 8, b = a + PI_F / 8, r0 = 40 * cosf(B[i]), r1 = 40 * cosf(B[i + 1]), y0 = 40 * sinf(B[i]), y1 = 40 * sinf(B[i + 1]);   // vu de l'intérieur
		fQuad((float[4][3]){{sinf(b) * r0, y0, cosf(b) * r0}, {sinf(a) * r0, y0, cosf(a) * r0}, {sinf(a) * r1, y1, cosf(a) * r1}, {sinf(b) * r1, y1, cosf(b) * r1}}, (uint32_t[4]){C[i], C[i], C[i + 1], C[i + 1]}); } mCiel = fFin();
	fDebut(); fUni(true); fCouleur(0xFFFFFF); static const float N[5][4] = {{0, 0, 0, 1}, {1.1f, -.1f, .1f, .75f}, {-1.1f, -.15f, 0, .7f}, {.5f, .35f, -.1f, .7f}, {-2, -.3f, 0, .45f}}; for (int i = 0; i < 5; i++) ICI(N[i][0], N[i][1], N[i][2]) { fEchelle(1, .72f, .6f); fSphere(N[i][3], 10, 7); } mNuage = fFin();
	// île de l'accueil
	fDebut(); fBord(true); fCouleur(0x7ED957); ICI(0, -.25f, 0) fCylindre(4.7f, 4.5f, .5f, 30, true); fCouleur(0xC98A55); ICI(0, -1.15f, 0) fCylindre(4.45f, 2.6f, 1.3f, 24, true); fBord(false);
	fCouleur(0xF6E3B0); ICI(0, .012f, 1.2f) { fEchelle(1.25f, 1, .55f); fDisque(2.6f, 24); }
	arbre(-3.3f, 0, -1.7f, 1.35f); arbre(3.5f, 0, -1.3f, 1.15f); arbre(-1.9f, 0, -3, 1); arbre(2, 0, -3, 1.25f); fleur(-3.5f, 0, 1.2f, 0xF45FAE); fleur(3.7f, 0, .9f, 0xFFFFFF); fleur(-2.9f, 0, 2.4f, 0xF0483E); fleur(3, 0, 2.5f, 0x9257E8); mIle = fFin();
	// plateau de jeu : disque teinté selon le mini-jeu, ampoules autour
	fDebut(); fCouleur(0xFFFFFF); fDisque(5, 36); fCouleur(0xE4E8F2); ICI(0, .01f, 0) fDisque(3.7f, 32); ICI(0, -.4f, 0) fCylindre(5, 5, .8f, 36, false); mScene = fFin();
	fDebut(); fBord(true); fCouleur(0xF7C21B); ICI(0, -.12f, 0) fCylindre(5.14f, 5.14f, .3f, 36, false); fBord(false); fUni(true); for (int i = 0; i < 30; i++) { float a = (i + .5f) * PI_F / 15; fCouleur(i & 1 ? 0xFFF6C8 : 0xFFFFFF); ICI(sinf(a) * 5.16f, -.12f, cosf(a) * 5.16f) fSphere(.10f, 6, 4); } fUni(false);
	fCouleur(0x3E5FB8); ICI(0, -.7f, 0) fCylindre(5.3f, 5.7f, .9f, 36, true); mBord = fFin();
	fDebut(); fBord(true); ICI(0, -.5f, 0) fBoite(.94f, 1, .94f); mPilier = fFin();                                    // sommet en y = 0
	fDebut(); fBord(true); fSphere(.42f, 16, 11); mFeu = fFin();
	fDebut(); fBord(true); fCouleur(0x5A6478); ICI(0, 1, 0) fCylindre(.1f, .12f, 2, 10, false); fCouleur(0x3C4763); ICI(0, 2.45f, 0) fBoiteRonde(1.3f, 1.3f, .5f, .2f); fCylindre(.5f, .6f, .16f, 16, true); mTotem = fFin();
	// jardin des taupes
	fDebut(); fCouleur(0x9BD63C); ICI(0, -.01f, 0) fDisque(13, 24); fCouleur(0x86C52F); ICI(0, 0, 0) { fPlace(0, .005f, 0); fEchelle(6.4f, 1, 5); static const uint32_t q[4] = {0xA6E04A, 0xA6E04A, 0x92D038, 0x92D038}; fQuad((float[4][3]){{-.5f, 0, .5f}, {.5f, 0, .5f}, {.5f, 0, -.5f}, {-.5f, 0, -.5f}}, q); }
	fBord(true); fCouleur(0xF1E0B0); for (int k = -1; k <= 1; k += 2) { ICI(k * 3.25f, .13f, 0) fBoite(.2f, .3f, 5.4f); ICI(0, .13f, k * 2.6f) fBoite(6.7f, .3f, .2f); }
	for (int i = 0; i < TROUS; i++) ICI((i % 3 - 1) * 2.05f, .02f, (i / 3 - 1) * 1.62f) { fBord(true); fCouleur(0xB57A4B); fSauve(); fTourneX(PI_F / 2); fEchelle(1, 1, .7f); fTore(.62f, .14f, 6, 18, 2 * PI_F); fRend(); fBord(false); fUni(true); fCouleur(0x43281A); fPlace(0, .012f, 0); fDisque(.60f, 18); fUni(false); }
	arbre(-5, 0, -3.5f, 1.5f); arbre(5.2f, 0, -3.2f, 1.7f); arbre(-6.4f, 0, 0, 1.3f); arbre(6.5f, 0, .5f, 1.2f); fleur(-4.2f, 0, 2, 0xFFFFFF); fleur(4.2f, 0, 2.2f, 0xF45FAE); mJardin = fFin();
	fDebut(); fBord(true); fCouleur(0xFFFFFF); ICI(0, .28f, 0) fCapsule(.42f, .5f, 14); fBord(false); fUni(true); for (int k = -1; k <= 1; k += 2) { fCouleur(0xFFFFFF); ICI(k * .15f, .62f, .37f) { fEchelle(1, 1.3f, .5f); fSphere(.075f, 7, 5); } fCouleur(ENCRE); ICI(k * .14f, .61f, .41f) fSphere(.04f, 6, 4); }
	fCouleur(0xFF7A9A); ICI(0, .48f, .42f) { fEchelle(1.2f, .8f, .7f); fSphere(.10f, 8, 5); } fCouleur(0xFFFFFF); ICI(0, .33f, .415f) fBoite(.10f, .11f, .03f); mTaupe = fFin();
	// un couloir de l'escalier (12 marches vers la droite), teinté par joueur
	fDebut(); for (int k = 1; k <= MARCHES; k++) { fCouleur(k & 1 ? 0xFFFFFF : 0xE6E9F1); ICI(k * .72f, k * .19f, 0) fBoite(.72f, k * .38f, .78f); } mCouloir = fFin();
	// table des gobelets
	fDebut(); for (int i = -9; i <= 9; i++) { fCouleur(i & 1 ? 0x8439E0 : 0x6A2BC0); ICI(i * .95f, 2.5f, -3.2f) { fEchelle(1, 1, .5f); fCylindre(.56f, .56f, 9, 8, false); } }
	fBord(true); fCouleur(0x2FC36B); ICI(0, -.15f, 0) fBoite(10, .3f, 3.6f); fCouleur(0x9A6542); ICI(0, -.8f, 1.7f) fBoite(10.2f, 1, .3f); fBord(false); for (int k = -1; k <= 1; k += 2) { fCouleur(0xFFF4DC); ICI(k * 4.3f, .4f, -.9f) fCylindre(.16f, .18f, .8f, 10, true); fUni(true); fCouleur(SOLEIL); ICI(k * 4.3f, 1, -.9f) { fEchelle(1, 1.7f, 1); fSphere(.11f, 8, 6); } fUni(false); } mTable = fFin();
	fDebut(); fBord(true); fCouleur(0xF0483E); fProfil((float[6][2]){{.56f, 0}, {.53f, .2f}, {.46f, .8f}, {.42f, 1.1f}, {.36f, 1.18f}, {0, 1.18f}}, 6, 18); fBord(false); fCouleur(0xFFFFFF); ICI(0, .52f, 0) fCylindre(.50f, .535f, .26f, 18, false); ICI(0, .04f, 0) fCylindre(.585f, .60f, .08f, 18, true); mGobelet = fFin();
	fDebut(); fBord(true); fCouleur(SOLEIL); fSphere(.27f, 14, 9); mBalle = fFin();
	// tremplin
	fDebut(); fCouleur(0x9A6542); { float L = hypotf(7, 3.9f); ICI(-3.5f, 3.35f, 0) { fTourneZ(-atan2f(3.9f, 7)); fBord(true); fBoite(L, .22f, 5.2f); fBord(false); } for (int i = 0; i < 4; i++) for (int k = -1; k <= 1; k += 2) { float x = -6.7f + i * 1.9f, h = 5.05f - i * 1.06f + 1; ICI(x, h / 2 - 1.1f, k * 2.2f) fBoite(.18f, h, .18f); } }
	fCouleur(0xF0483E); ICI(.05f, 1.42f, 0) fBoite(.2f, .34f, 5.3f);
	{ uint32_t c[4] = {0xFFFFFF, 0xF2FAFF, 0xF2FAFF, 0xFFFFFF}; for (int i = -1; i < 12; i++) { float x0 = i * 1.2f, x1 = x0 + 1.2f; 
#define PISTE(x) (x < 0 ? 1.0f : 1.0f - (x) * (x) * .022f - (x) * .06f)
		fQuad((float[4][3]){{x0, PISTE(x0), 9}, {x1, PISTE(x1), 9}, {x1, PISTE(x1), -9}, {x0, PISTE(x0), -9}}, c); } fQuad((float[4][3]){{-14, .2f, 9}, {-1.2f, 1, 9}, {-1.2f, 1, -9}, {-14, .2f, -9}}, c); 
		uint32_t b[4] = {0xDCEEFA, 0xDCEEFA, 0xFFFFFF, 0xFFFFFF}; fQuad((float[4][3]){{-16, -9, 9}, {0, -9, 9}, {0, 1, 9}, {-16, .1f, 9}}, b); for (int i = 0; i < 12; i++) { float x0 = i * 1.2f, x1 = x0 + 1.2f; fQuad((float[4][3]){{x0, -9, 9}, {x1, -9, 9}, {x1, PISTE(x1), 9}, {x0, PISTE(x0), 9}}, b); } }
	for (int m = 60; m <= 140; m += 20) { float x = .6f + (m - 40) * .105f; fCouleur(m == 140 ? 0xF0483E : 0x2F7BEF); ICI(x, PISTE(x) + .02f, 0) fBoite(.09f, .05f, 5.6f); ICI(x, PISTE(x) + .5f, -2.9f) fBoite(.07f, 1, .07f); fCouleur(m == 140 ? 0xFF8A1F : 0x4FB3F6); ICI(x + .25f, PISTE(x) + .85f, -2.9f) fBoite(.5f, .3f, .05f); }
	static const float SP[8][3] = {{2.4f, -4.4f, 1.5f}, {5, -5, 1.9f}, {7.4f, -4.3f, 1.4f}, {9.6f, -5.2f, 2}, {12, -4.6f, 1.6f}, {-9, -4, 1.8f}, {-10.5f, -2, 1.4f}, {.8f, -6, 1.7f}}; for (int i = 0; i < 8; i++) sapin(SP[i][0], (SP[i][0] < 0 ? .4f : PISTE(SP[i][0])) - .05f, SP[i][1], SP[i][2]); mTremplin = fFin();
	// podium et socle de l'éditeur
	fDebut(); fBord(true); static const float H[3] = {1.5f, 1, .6f}; static const uint32_t CP[3] = {SOLEIL, 0xDCE3EC, 0xD88A4E}; for (int i = 0; i < 3; i++) { fCouleur(CP[i]); ICI(i == 0 ? 0 : i == 1 ? -1.45f : 1.45f, H[i] / 2, 0) fBoiteRonde(1.42f, H[i], 1.3f, .08f); } mPodium = fFin();
	fDebut(); fBord(true); fCouleur(0xFFFFFF); ICI(0, -.1f, 0) fCylindre(.62f, .68f, .2f, 24, true); fBord(false); fCouleur(SOLEIL); ICI(0, .005f, 0) fDisque(.52f, 24); mSocle = fFin();
}
void scFin(void) { Maille *l[] = {&mCiel, &mIle, &mNuage, &mScene, &mBord, &mPilier, &mFeu, &mTotem, &mJardin, &mTaupe, &mCouloir, &mTable, &mGobelet, &mBalle, &mTremplin, &mPodium, &mSocle}; for (unsigned i = 0; i < sizeof l / sizeof *l; i++) fLibere(l[i]); }

// ───────────── Avatars ─────────────
static void prepare(Pion *p, const Avatar *a, bool bot) {
	if (p->pret && !memcmp(&p->av, a, sizeof *a) && p->bot == bot && p->c1 == teinte(a->corps) && p->c2 == teinte(a->accent)) return;
	p->c1 = teinte(a->corps); p->c2 = teinte(a->accent);
	fLibere(&p->m); fLibere(&p->dodo); p->m = avatarMaille(a, bot, false); p->av = *a; p->bot = bot; if (!p->pret) { p->taille = 0; p->tt = 1; } p->pret = true;
}
void scOublie(void) { for (int i = P.n; i < MAXJ; i++) if (pi[i].pret) { fLibere(&pi[i].m); fLibere(&pi[i].dodo); pi[i].pret = false; } }
static void va(int i, float x, float y, float z, float ry) { Pion *p = &pi[i]; p->tx = x; p->ty = y; p->tz = z; p->tr = ry; p->vu = true; if (tSc == 0) { p->x = x; p->y = y; p->z = z; p->ry = ry; } }
static float rangee(int k, int n) { float e = fminf(1.25f, 7.6f / n); return (k - (n - 1) / 2.f) * e; }

static int bonneScene(void) {
	if (ecran == A_EDIT || (ecran == A_FICHE && fiche >= 0)) return SC_EDIT;
	if (ecran != A_PARTIE || (P.enLigne && LG.autre)) return SC_ILE;
	if (P.etape == ET_PODIUM) return SC_PODIUM;
	if (P.etape == ET_RESULTATS) return SC_PLATEAU;
	switch (P.m.id) { case MG_TAUPES: return SC_JARDIN; case MG_ESCALIER: return SC_ESCALIER; case MG_GOBELETS: return SC_GOBELETS; case MG_TREMPLIN: return SC_TREMPLIN; default: return SC_PLATEAU; }
}
static float hautPilier(int i) {
	const Mini *m = &P.m; if (P.etape == ET_RESULTATS) { if (!P.participe[i]) return .06f; int der = 0; for (int k = 0; k < P.n; k++) if (P.place[k] > der) der = P.place[k]; return .25f + 1.45f * (der ? 1 - (float)P.place[i] / der : 1); }
	if (P.etape != ET_JEU) return .28f;
	if (m->id == MG_CALCUL || m->id == MG_COULEURS) { int mx = m->id == MG_CALCUL ? 12 : 24; for (int k = 0; k < P.n; k++) if (m->score[k] > mx) mx = m->score[k]; return .28f + 1.7f * m->score[i] / mx; }
	return .28f;
}
void scMaj(float dt) {
	int n = bonneScene(); if (n != scene) { scene = n; tSc = 0; } const Mini *m = &P.m; int h = partieHumain(&P);
	bool seul = !P.n && ecran == A_LIGNE && S.nProfils; nPi = P.n ? P.n : seul ? 1 : ecran == A_TITRE ? 4 : 0;
	for (int i = 0; i < nPi; i++) { if (P.n) prepare(&pi[i], &P.j[i].av, P.j[i].bot); else prepare(&pi[i], seul ? &S.p[J.moi].av : &FIGURANTS[i], false); pi[i].vu = false; pi[i].tt = 1; pi[i].penche *= 1 - fminf(1, dt * 8); }
	Camera c = {0, 2.5f, 8.2f, 0, 1.25f, 0, 38};
	switch (scene) {
		case SC_ILE: for (int i = 0; i < nPi; i++) { float a = nPi > 1 ? -1.05f + 2.1f * i / (nPi - 1) : 0; va(i, sinf(a) * 3.1f, 0, .2f + cosf(a) * 1.5f, a * .35f); } c = (Camera){sinf(temps * .23f) * 1.4f, 2.4f, 8.6f, 0, 1.55f, 0, 35}; break;
		case SC_EDIT: { const Avatar *a = ecran == A_EDIT ? &avEdit : &P.j[fiche].av; prepare(&pe, a, ecran != A_EDIT && P.j[fiche].bot); pe.tt = 1; pe.ry = sinf(temps * .9f) * .75f; c = (Camera){0, 1.15f, 3.3f, 0, .66f, 0, 36}; break; }
		case SC_PLATEAU: { int k = 0, nb = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i]; for (int i = 0; i < P.n; i++) if (P.participe[i]) { va(i, rangee(k++, nb), hautPilier(i), 0, 0); if (P.etape == ET_RESULTATS) { bool bas = P.gain[i] < 0; pi[i].penche += ((bas ? .22f : 0) - pi[i].penche) * fminf(1, dt * 9); } }
			float d = fmaxf(6.4f, (fminf(1.25f, 7.6f / nb) * (nb - 1) + 1.9f) / 1.10f); if (m->id == MG_DEGAINE && P.etape != ET_RESULTATS) c = (Camera){0, 2.1f, fmaxf(d, 7) + .3f, 0, 1.62f, 0, 38}; else c = (Camera){0, 2.3f, d, 0, P.etape == ET_RESULTATS ? 1.5f : 1.38f, 0, 38}; break; }
		case SC_JARDIN: { int k = 0, nb = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i]; for (int i = 0; i < P.n; i++) if (P.participe[i]) va(i, rangee(k++, nb), 0, -3.35f, 0); c = (Camera){0, 6.3f, 7.4f, 0, -.1f, -.7f, 40}; break; }
		case SC_ESCALIER: { int k = 0, nb = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i]; float haut = 0; for (int i = 0; i < P.n; i++) if (P.participe[i]) { int e = P.etape == ET_JEU ? m->hauteur[i] : 0; if (e > haut) haut = e; va(i, e * .72f, e * .38f, (k++ - (nb - 1) / 2.f) * fminf(1.15f, 6.2f / nb), -.25f); if (P.participe[i]) pi[i].tt = 1.3f; }
			c = (Camera){-5.2f, 7.4f, 9.6f, 3.7f, 1.75f, .3f, 43}; break; }
		case SC_GOBELETS: c = (Camera){0, 3.4f, 6.6f, 0, .75f, 0, m->gobelets > 4 ? 46 : 40}; break;
		case SC_TREMPLIN: { int k = 0, nb = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i] && (P.etape != ET_JEU || m->joue[i]) && i != h;
			for (int i = 0; i < P.n; i++) { if (!P.participe[i] || (P.etape == ET_JEU && !m->joue[i])) continue; float z = i == h ? 2.1f : 1.5f - (nb > 1 ? 3.4f * k++ / (nb - 1) : (k++, 1.7f));
				float x = -6.6f, y = 5.18f, pen = 0; bool course = P.etape == ET_JEU && m->phase != TR_PRET;
				if (course) { int t = m->t - m->depart, saute = m->appui[i] >= 0 ? m->appui[i] : t; float a = fminf(1, saute / (float)m->cible); a *= a; float sx = -6.6f + 6.6f * a, sy = 5.18f - 3.68f * a; x = sx; y = sy;
					bool parti = m->appui[i] >= 0 || t > m->cible; if (parti) { int d = tremplinMetres(saute, m->cible); float f = borne((t - fminf(saute, m->cible)) / 1100.f, 0, 1);
						if (!d) { x = sx + f * 1.6f; y = sy + f * (PISTE(1.6f) - sy) + sinf(f * PI_F) * .4f; pen = -f * 3.1f; if (f >= 1) y += .8f; }
						else { float lx = .6f + (d - 40) * .105f, ly = PISTE(lx); x = sx + (lx - sx) * f; y = sy + (ly - sy) * f + sinf(f * PI_F) * (.7f + d * .013f); pen = sinf(f * PI_F) * -.35f; } } }
				va(i, x, y, z, PI_F * .32f); pi[i].x = x; pi[i].y = y; pi[i].z = z; pi[i].penche = pen; pi[i].tt = 1.5f; }
			c = (Camera){1.9f, 4.2f, 17.5f, 1.9f, 1.9f, 0, 40}; break; }
		case SC_PODIUM: { static const float X[3] = {0, -1.45f, 1.45f}, Y[3] = {1.5f, 1, .6f}; int pris[3] = {0}, reste = 0, autres = 0; for (int i = 0; i < P.n; i++) autres += P.rang[i] > 2 || (P.rang[i] > 0 && 0);
			for (int i = 0; i < P.n; i++) { int r = P.rang[i]; if (r <= 2) { int q = pris[r]++; float dx = q ? (q & 1 ? .5f : -.5f) : 0; va(i, X[r] + dx, Y[r], q * -.1f, 0); } else { va(i, (reste & 1 ? 1 : -1) * (2.8f + (reste / 2) * .75f), 0, .6f + (reste / 2) * .3f, 0); reste++; pi[i].penche += (.16f - pi[i].penche) * fminf(1, dt * 9); } }
			(void)autres; float a = sinf(temps * .35f) * .32f; float d = P.n > 5 ? 11 : 9; c = (Camera){sinf(a) * d, 3.1f, cosf(a) * d, 0, 1.35f, 0, 36}; break; }
	}
	for (int i = 0; i < nPi; i++) { Pion *p = &pi[i]; if (!p->vu) continue; float k = fminf(1, dt * (scene == SC_ESCALIER ? 5 : 8)); 
		if (scene != SC_TREMPLIN) { p->x += (p->tx - p->x) * k; p->y += (p->ty - p->y) * k; p->z += (p->tz - p->z) * k; } p->ry += (p->tr - p->ry) * k; p->taille += (p->tt - p->taille) * fminf(1, dt * 9);
		if (ecran == A_PARTIE && P.etape == ET_JEU && m->flashA[i] != p->vuFlash) { p->vuFlash = m->flashA[i]; if (m->flash[i] > 0) p->saut = 1; }
		if (scene == SC_PODIUM && P.gagnant[i] && p->saut <= 0) p->saut = 1;
		if (scene == SC_PLATEAU && P.etape == ET_RESULTATS && P.place[i] == 0 && p->saut <= 0 && fmodf(temps + i * .3f, 1.6f) < .1f) p->saut = 1;
		if (scene == SC_ESCALIER && fabsf(p->tx - p->x) > .25f && p->saut <= 0) p->saut = 1;
		p->saut -= dt * 2.6f; if (p->saut < 0) p->saut = 0; }
	pe.taille += (1 - pe.taille) * fminf(1, dt * 9);
	if (tSc == 0) cam = c; else { float k = fminf(1, dt * 4); float *a = (float *)&cam, *b = (float *)&c; for (int i = 0; i < 7; i++) a[i] += (b[i] - a[i]) * k; }
	tSc += dt; camV = cam;
}
static void dessinePion(const Pion *p, int i, bool ombre) {
	if (!p->pret || p->taille < .02f) return;
	float s = p->taille, b = sinf(p->saut * PI_F), resp = sinf(temps * 3.1f + i * 1.7f) * .018f, y = p->y + b * .42f, ec = 1 + resp + b * .06f - (p->saut > 0 && p->saut < .15f ? .08f : 0);
	if (ombre) rOmbre(p->x, p->y, p->z, .36f * s, 1 - b * .5f);
	C3D_Mtx m; Mtx_Identity(&m); Mtx_Translate(&m, p->x, y, p->z, true); Mtx_RotateY(&m, p->ry, true); if (p->penche) { if (scene == SC_TREMPLIN) { Mtx_Translate(&m, 0, .5f, 0, true); Mtx_RotateX(&m, -p->penche, true); Mtx_Translate(&m, 0, -.5f, 0, true); } else Mtx_RotateZ(&m, p->penche, true); }
	Mtx_Scale(&m, s * (2 - ec), s * ec, s * (2 - ec)); rMaille(&p->m, &m, 0xFFFFFF, 1, scene == SC_EDIT ? .014f : .026f);
}
static uint32_t coulJ(int i) { return teinte(P.j[i].av.corps); }
void scDessine(float iod) {
	const Mini *m = &P.m; bool jeu = ecran == A_PARTIE && P.etape == ET_JEU; rVue(&camV, iod); C3D_Mtx q;
	bool nuit = scene == SC_PLATEAU || scene == SC_PODIUM; q = pose(camV.x, 0, camV.z, 0, 1); if (scene != SC_GOBELETS) rMaille(&mCiel, &q, nuit ? 0x86A6F0 : 0xFFFFFF, 1, 0);
	if (scene == SC_ILE || scene == SC_ESCALIER || scene == SC_TREMPLIN || scene == SC_EDIT) for (int i = 0; i < 4; i++) { float x = fmodf(i * 9.3f + temps * (.25f + i * .05f), 36) - 18; q = pose(x + camV.vx, (scene == SC_ILE ? 4.2f : 6) + (i * 37 % 5) * .75f, -15 - i * 1.5f, 0, .9f + i * .18f); rMaille(&mNuage, &q, 0xFFFFFF, .92f, 0); }
	switch (scene) {
		case SC_ILE: q = pose(0, sinf(temps * .8f) * .05f, 0, 0, 1); rMaille(&mIle, &q, 0xFFFFFF, 1, .03f); break;
		case SC_EDIT: q = pose(0, 0, 0, temps * .3f, 1); rMaille(&mSocle, &q, 0xFFFFFF, 1, .014f); dessinePion(&pe, 0, true); return;
		case SC_PLATEAU: { q = pose(0, 0, 0, 0, 1); rMaille(&mScene, &q, P.etape == ET_RESULTATS ? 0x4F7BE8 : COUL_MINI[m->id], 1, 0); rMaille(&mBord, &q, 0xFFFFFF, 1, .03f);
			for (int i = 0; i < P.n; i++) if (pi[i].vu) { Pion *p = &pi[i]; Mtx_Identity(&q); Mtx_Translate(&q, p->x, p->y, p->z, true); float l = fminf(1, 7.6f / 1.25f / P.n * 1.0f + .12f); Mtx_Scale(&q, l, fmaxf(.05f, p->y), l); rMaille(&mPilier, &q, melange(coulJ(i), 0xFFFFFF, .25f), 1, .03f); }
			if (m->id == MG_DEGAINE && P.etape != ET_RESULTATS && P.etape != ET_REGLES) { bool go = jeu && m->phase == DEG_GO; q = pose(0, .5f, -2, 0, 1); rMaille(&mTotem, &q, 0xFFFFFF, 1, .03f); q = pose(0, 2.95f, -1.68f, 0, go ? 1.15f + .1f * sinf(temps * 20) : 1); rMaille(&mFeu, &q, go ? 0x38E06F : jeu && m->phase == DEG_FIN ? 0x8A93A8 : 0xFF5A3C, 1, .03f); } break; }
		case SC_JARDIN: q = pose(0, 0, 0, 0, 1); rMaille(&mJardin, &q, 0xFFFFFF, 1, .03f);
			if (jeu) for (int k = 0; k < MAXTAUPES; k++) { const Taupe *t = &m->taupes[k]; if (!t->on) continue; int h = partieHumain(&P); float mo = lisse((m->t - t->de) / 130.f); if (m->t > t->a) mo = 1 - lisse((m->t - t->a) / 130.f); bool ko = h >= 0 && m->tapee[h][t->id]; if (ko) mo *= .45f;
				Mtx_Identity(&q); Mtx_Translate(&q, (t->trou % 3 - 1) * 2.05f, -.98f + mo * .95f, (t->trou / 3 - 1) * 1.62f, true); Mtx_RotateX(&q, -.18f, true); if (ko) Mtx_Scale(&q, 1.2f, .75f, 1.2f); if (mo > .02f) rMaille(&mTaupe, &q, t->doree ? 0xFFC930 : 0xA8694A, 1, .03f); } break;
		case SC_ESCALIER: { int k = 0, nb = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i]; q = pose(4, -.02f, 0, 0, 1); { C3D_Mtx s = q; Mtx_Scale(&s, 2.6f, 1, 2.2f); rMaille(&mScene, &s, 0x8ED84F, 1, 0); }
			for (int i = 0; i < P.n; i++) if (P.participe[i]) { float l = fminf(1.15f, 6.2f / nb); q = pose(0, 0, (k++ - (nb - 1) / 2.f) * l, 0, 1); Mtx_Scale(&q, 1, 1, l * .975f / .78f); rMaille(&mCouloir, &q, melange(coulJ(i), 0xFFFFFF, .35f), 1, 0); }
			Mtx_Identity(&q); Mtx_Translate(&q, 12 * .72f + .86f, 12 * .38f, 0, true); Mtx_Scale(&q, 1.02f, 12 * .38f, nb * fminf(1.15f, 6.2f / nb) / .94f); rMaille(&mPilier, &q, SOLEIL, 1, .03f); break; }
		case SC_GOBELETS: { q = pose(0, 0, 0, 0, 1); rMaille(&mTable, &q, 0xFFFFFF, 1, .03f); int n = jeu ? m->gobelets : 3; float e = n > 4 ? 1.4f : 1.55f;
			float leve = 0; if (jeu && m->phase == GOB_MONTRE) { float t = 2400 - (float)reste(m->finPhase, m->t); leve = lisse((t - 200) / 300) * (1 - lisse((t - 1600) / 350)); } if (jeu && m->phase == GOB_REVELE) leve = lisse((2300 - (float)reste(m->finPhase, m->t)) / 300);
			for (int g = 0; g < n; g++) { float z = 0, x = jeu ? gobeletX(m, g, &z) : g; x = (x - (n - 1) / 2.f) * e; z *= .85f; bool b = jeu && g == m->balle; float l = b ? leve * 1.25f : 0; rOmbre(x, 0, z, .66f, 1); if (b && leve > .02f) { C3D_Mtx s = pose(x, .27f, z, 0, 1); rMaille(&mBalle, &s, 0xFFFFFF, 1, .025f); } q = pose(x, l, z - l * .25f, 0, 1); rMaille(&mGobelet, &q, 0xFFFFFF, 1, .028f); }
			return; }
		case SC_TREMPLIN: q = pose(0, 0, 0, 0, 1); rMaille(&mTremplin, &q, 0xFFFFFF, 1, .035f); break;
		case SC_PODIUM: q = pose(0, 0, 0, 0, 1); rMaille(&mScene, &q, 0xF0483E, 1, 0); rMaille(&mBord, &q, 0xFFFFFF, 1, .03f); rMaille(&mPodium, &q, 0xFFFFFF, 1, .025f); break;
	}
	for (int i = 0; i < nPi; i++) if (pi[i].vu) dessinePion(&pi[i], i, !(scene == SC_TREMPLIN));
}

// ───────────── Textes de l'écran du haut ─────────────
static void bandeau(const char *t, uint32_t c) { float l = largeur(15, t) + 26; arrondi(200 - l / 2, 7, l, 24, 12, ENCRE); arrondi(200 - l / 2 + 2, 9, l - 4, 20, 10, c); texte(200, 10.5f, 15, BLANC, 1, "%s", t); }
static void pastilles(void) {                // une pastille par joueur, avec son score
	const Mini *m = &P.m; int nb = 0, k = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i]; if (!nb) return; float l = fminf(96, 392.f / nb), x = 200 - l * nb / 2; int h = partieHumain(&P);
	for (int i = 0; i < P.n; i++) if (P.participe[i]) {
		float a = x + l * k++; char b[24] = ""; int s = m->score[i];
		switch (m->id) { case MG_DEGAINE: if (m->tour && m->dGenre[i][m->tour - 1] == DEG_FAUX) snprintf(b, 24, "Trop tôt"); else if (m->tour && m->dGenre[i][m->tour - 1] == DEG_TEMPS) snprintf(b, 24, "%d ms", m->dMs[i][m->tour - 1]); else if (m->tour && m->dGenre[i][m->tour - 1] == DEG_RATE) snprintf(b, 24, "Raté"); else snprintf(b, 24, "..."); break;
			case MG_CHRONO: if (m->phase == CH_RESULTAT && m->joue[i]) { int e = m->essai[i]; char q[16]; secondes(q, 16, e < 0 ? -e : e); snprintf(b, 24, "%c%s", e < 0 ? '-' : '+', q); } else if (m->phase == CH_COURSE && m->joue[i]) snprintf(b, 24, m->appui[i] >= 0 ? "STOP" : "..."); else if (s) secondes(b, 24, s); break;
			case MG_TREMPLIN: if (m->phase == TR_RESULTAT && m->joue[i]) { if (m->essai[i]) snprintf(b, 24, "%d m", m->essai[i]); else snprintf(b, 24, "Chute !"); } else if (s) snprintf(b, 24, "%d m", s); break;
			case MG_ESCALIER: if (m->phase == ESC_REVELE) snprintf(b, 24, m->coince[i] ? "%d bloqué" : "+%d", m->choix[i]); else snprintf(b, 24, m->choix[i] ? "Prêt" : "%d/12", s); break;
			default: snprintf(b, 24, "%d", s); }
		arrondi(a + 1, 213, l - 2, 25, 10, ENCRE); arrondi(a + 2.5f, 214.5f, l - 5, 22, 9, i == h ? SOLEIL : BLANC); tete(a + 13, 226, 7.5f, &P.j[i].av, false);
		float px = 14, w = largeur(px, b); if (w > l - 27) px *= (l - 27) / w; uint32_t c = ENCRE; if (m->t - m->flashA[i] < 700 && m->flashA[i]) c = m->flash[i] < 0 ? 0xC8281E : 0x16803F; if (P.etape != ET_JEU) snprintf(b, 24, "%s", ""); if (m->id == MG_ESCALIER && m->phase == ESC_REVELE) c = m->coince[i] ? 0xC8281E : 0x16803F; texte(a + 23 + (l - 26) / 2, 225.5f - px * .56f, px, c, 1, "%s", b); }
}
static void confettis(void) { static const uint32_t C[6] = {0xF0483E, 0xFFC83D, 0x2DB866, 0x2F7BEF, 0xF45FAE, 0x9257E8}; for (int i = 0; i < 46; i++) { float v = 38 + i * 13 % 37, y = fmodf(tSc * v + i * 53, 290) - 25; if (tSc * v < y - 20 - i * 3) continue; float x = i * 97 % 400 + sinf(temps * 2 + i) * 12, l = 3 + 3 * fabsf(sinf(temps * 5 + i)); rect(x, y, l, 6, C[i % 6], 255); } }
void scPar_dessus(void) {
	const Mini *m = &P.m; char b[80];
	if (ecran == A_TITRE) { float o = sinf(temps * 2) * 2; titre(200, 12 + o, 62, SOLEIL, 1, "RzParty"); titre(200, 73 + o, 21, BLANC, 1, "Le jeu de fête, sur 3DS");  return; }
	if (ecran == A_SALON || ecran == A_AJOUT || (ecran == A_MINIS && !P.enLigne)) { titre(200, 8, 32, BLANC, 1, "Le salon"); if (!P.n) texte(200, 50, 17, ENCRE, 1, "Ajoute au moins deux joueurs pour commencer"); return; }
	if (ecran == A_RECORDS) { titre(200, 8, 32, BLANC, 1, "Les records"); return; }
	if (ecran == A_FICHE && fiche >= 0 && fiche < P.n) { titre(200, 8, 30, BLANC, 1, "%s", P.j[fiche].nom); return; }
	if (ecran == A_LIGNE) {
		if (LG.etat == LG_SALON && P.enLigne) { titre(200, 6, 20, BLANC, 1, "Salon"); titre(200, 26, 54, SOLEIL, 1, "%s", LG.code); char q[140]; snprintf(q, sizeof q, "Tes amis tapent ce code sur %s", J.serveur); float l = largeur(14, q) + 22; arrondi(200 - l / 2, 86, l, 22, 11, ENCRE); texte(200, 89, 14, BLANC, 1, "%s", q); }
		else titre(200, 8, 32, BLANC, 1, "Jouer en ligne"); return; }
	if (ecran != A_PARTIE) return;
	if (P.enLigne && LG.etat == LG_REPRISE) { titre(200, 100, 24, 0xFFB3A8, 1, "Je reprends ta place..."); }
	if (P.enLigne && LG.autre) { titre(200, 8, 28, SOLEIL, 1, "%s", LG.nomMini[0] ? LG.nomMini : "Partie en cours"); return; }
	int h = partieHumain(&P);
	switch (P.etape) {
		case ET_REGLES: titre(200, 5, 36, SOLEIL, 1, "%s", FICHES[m->id].nom); break;
		case ET_PASSE: titre(200, 40, 30, BLANC, 1, "%s%s !", autour(P.j[h].nom), P.j[h].nom); break;
		case ET_DECOMPTE: { int s = (reste(P.finEtape, P.t) + 999) / 1000; float f = fmodf((reste(P.finEtape, P.t)) / 1000.f, 1); titre(200, 70 - f * 14, 72 + f * 28, SOLEIL, 1, "%d", s < 1 ? 1 : s); break; }
		case ET_JEU:
			switch (m->id) {
				case MG_DEGAINE: snprintf(b, sizeof b, "Manche %d sur 3", m->tour); bandeau(b, COUL_MINI[0]); if (m->phase == DEG_GO) { titre(82, 40, 56, 0x7CF29B, 1, "GO !"); titre(318, 40, 56, 0x7CF29B, 1, "GO !"); } break;
				case MG_CALCUL: bandeau("Résous un maximum de calculs", COUL_MINI[1]); if (h >= 0) titre(200, 38, 44, BLANC, 1, "%s", m->q.texte); break;
				case MG_COULEURS: bandeau("Quelle est la couleur de l'ENCRE ?", COUL_MINI[5]); if (h >= 0) { static const uint32_t K[5] = {0xF0483E, 0x2F7BEF, 0x2DB866, 0xF2B705, 0x9257E8}; float l = 190; arrondi(200 - l / 2, 38, l, 46, 14, BLANC); texte(200, 42, 36, K[m->c.encre], 1, "%s", NOMS_COULEURS[m->c.mot]); } break;
				case MG_TAUPES: snprintf(b, sizeof b, "%d", (int)((reste(m->fin, m->t) + 999) / 1000)); bandeau(b, COUL_MINI[2]); break;
				case MG_CHRONO: { char q[16]; secondes(q, 16, m->cible); snprintf(b, sizeof b, "Manche %d sur 3   Objectif : %s", m->tour, q); bandeau(b, COUL_MINI[3]); arrondi(118, 38, 164, 48, 14, ENCRE); int t = m->phase == CH_COURSE ? m->t - m->depart : 0;
					if (m->phase == CH_COURSE && t > D_CHRONO_VISIBLE) titre(200, 45, 34, 0x5C6C96, 1, "?,?? s"); else if (m->phase == CH_RESULTAT) titre(200, 45, 34, SOLEIL, 1, "%s", q); else { secondes(q, 16, t); titre(200, 45, 34, 0x7CF29B, 1, "%s", q); } break; }
				case MG_ESCALIER: snprintf(b, sizeof b, m->phase == ESC_REVELE ? "Les choix !" : "Même choix : personne n'avance !"); bandeau(b, COUL_MINI[4]); break;
				case MG_GOBELETS: { static const char *T[4] = {"Regarde bien la balle...", "Ne la quitte pas des yeux !", "Où est la balle ?", ""}; snprintf(b, sizeof b, "%s", m->phase == GOB_REVELE ? (h >= 0 ? (m->choix[h] == m->reponse ? "Bien vu !" : m->choix[h] < 0 ? "Trop tard !" : "Raté !") : "La voilà !") : T[m->phase]); bandeau(b, COUL_MINI[6]); break; }
				case MG_TREMPLIN: snprintf(b, sizeof b, "Saut %d sur 3   Saute au dernier moment !", m->tour); bandeau(b, COUL_MINI[7]); break;
			}
			pastilles(); break;
		case ET_RESULTATS: titre(200, 8, 28, SOLEIL, 1, "%s", FICHES[m->id].nom); break;
		case ET_PODIUM: { confettis(); int g = 0, qui = 0; for (int i = 0; i < P.n; i++) if (P.gagnant[i]) { g++; qui = i; } if (g == 1) titre(200, 8, 32, SOLEIL, 1, "%s gagne !", P.j[qui].nom); else titre(200, 8, 32, SOLEIL, 1, "Égalité !"); break; }
	}
}
