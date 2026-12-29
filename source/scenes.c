// Écran du haut : décors 3D, avatars animés et textes par-dessus.
#include "appli.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

const uint32_t COUL_MINI[NB_MG] = {0xF0483E, 0x2F7BEF, 0x5DB52E, 0x18A9BD, 0x9257E8, 0xF45FAE, 0xFF8A1F, 0x4FA3F0,
	0x2EA36A, 0xE0A100, 0xD9643A, 0xB0703A, 0x3C9A3A, 0xD44FC0, 0x5B6CF0, 0xE0445E,
	0x3E9B6E, 0x5A6BA8, 0x7A3FB8, 0xC9862E, 0x2BA7DE, 0xE8742C, 0xD94A3D, 0x6FA52B, 0xF07FA8, 0xD8552F, 0x7D5BE0, 0x4FA82E,
	0xC98A1A, 0xE0527A, 0x3D8FD0, 0x2B9E52, 0x3AA6C9, 0x2E4C7E, 0xE09A1F, 0xB07A2A, 0x2F7BEF, 0xF08A3E, 0xC0392B};
enum { SC_ILE, SC_EDIT, SC_PLATEAU, SC_JARDIN, SC_ESCALIER, SC_GOBELETS, SC_TREMPLIN, SC_PODIUM, SC_LAB, SC_FORMES, SC_MAISON, SC_SALOON, SC_LIANE, SC_PHOTO, SC_RESSORT, SC_CADEAUX,
	SC_ESPACE, SC_FUSEE, SC_PAIN, SC_HAIES, SC_ESCARGOTS, SC_BOITES, SC_PAS, SC_BUT, SC_COFFRES, SC_FOULE, SC_COURSE, SC_SPIRALE, SC_FOIRE, SC_RIEN, NB_SC };
static Maille mCiel, mIle, mNuage, mScene, mBord, mPilier, mFeu, mJardin, mTaupe, mCouloir, mTable, mGobelet, mBalle, mTremplin, mPodium, mSocle, mTotem, mLab, mForme[4], mTableau, mMaison, mSaloon, mBandit, mHabitant, mJungle, mLiane, mStudio, mModele, mBouche, mRessort, mCadeau, mRuban;
static uint8_t labVu[LAB * LAB]; static bool labPret;
static int scene = -1; static Camera cam, camV; static float tSc;

typedef struct { Maille m, dodo; Avatar av; uint32_t c1, c2; bool bot, pret; float x, y, z, ry, tx, ty, tz, tr, saut, penche, taille, tt; uint32_t vuFlash; bool dort, vu; } Pion;
static Pion pi[MAXJ], pe, fig[4]; static int nPi;
static const Avatar FIGURANTS[4] = {{7, 2, 0, 0, 0, 1, 0, 1}, {0, 2, 3, 1, 1, 2, 0, 0}, {4, 8, 1, 5, 0, 3, 0, 3}, {9, 5, 2, 0, 5, 8, 4, 0}};   // sur l'île tant que personne ne joue

#define ICI(x, y, z) for (int _u = (fSauve(), fPlace(x, y, z), 1); _u; _u = (fRend(), 0))
static void arbre(float x, float y, float z, float s) { ICI(x, y, z) { fEchelle(s, s, s); fCouleur(0x9A6542); ICI(0, .3f, 0) fCylindre(.10f, .14f, .6f, 7, false); fBord(true); fCouleur(0x4FAE35); ICI(0, .95f, 0) fSphere(.52f, 10, 7); fCouleur(0x67C746); ICI(.28f, 1.25f, .1f) fSphere(.34f, 9, 6); fBord(false); } }
static void sapin(float x, float y, float z, float s) { ICI(x, y, z) { fEchelle(s, s, s); fCouleur(0x9A6542); ICI(0, .15f, 0) fCylindre(.08f, .1f, .3f, 6, false); fBord(true); fCouleur(0x2DB866); ICI(0, .6f, 0) fCone(.45f, .75f, 9); ICI(0, 1.05f, 0) fCone(.33f, .65f, 9); fBord(false); fCouleur(0xFFFFFF); ICI(0, 1.29f, 0) fCone(.115f, .20f, 9); } }
static void fleur(float x, float y, float z, uint32_t c) { ICI(x, y, z) { fUni(true); fCouleur(c); for (int i = 0; i < 5; i++) { float a = i * 1.2566f; ICI(cosf(a) * .07f, .05f, sinf(a) * .07f) { fEchelle(1, .5f, 1); fSphere(.05f, 5, 4); } } fCouleur(SOLEIL); ICI(0, .07f, 0) fSphere(.045f, 5, 4); fUni(false); } }

static void quadri(float x0, float y0, float x1, float y1, float z, uint32_t c) { uint32_t k[4] = {c, c, c, c}; fQuad((float[4][3]){{x0, y0, z}, {x1, y0, z}, {x1, y1, z}, {x0, y1, z}}, k); }
static void sol(float x0, float z0, float x1, float z1, float y, uint32_t c) { uint32_t k[4] = {c, c, c, c}; fQuad((float[4][3]){{x0, y, z1}, {x1, y, z1}, {x1, y, z0}, {x0, y, z0}}, k); }
#define PLI .92f
static void labMaille(void) {                 // un labyrinthe différent à chaque manche
	const Mini *m = &P.m; if (labPret && !memcmp(labVu, m->cases, sizeof labVu)) return;
	fLibere(&mLab); labPret = true; memcpy(labVu, m->cases, sizeof labVu); float o = -4.5f * PLI;
	fDebut(); sol(-14, -10, 14, 10, -.06f, 0x8ED84F); for (int y = 0; y < LAB; y++) for (int x = 0; x < LAB; x++) sol(o + x * PLI, o + y * PLI, o + (x + 1) * PLI, o + (y + 1) * PLI, 0, x == LAB - 1 && y == LAB - 1 ? SOLEIL : (x + y) & 1 ? 0xF1E3B8 : 0xE9D8A4);
	fBord(true); for (int y = 0; y <= LAB; y++) for (int x = 0; x <= LAB; x++) {
		bool h = x < LAB && (y == LAB || y == 0 || !(m->cases[y * LAB + x] >> VERS_HAUT & 1)), v = y < LAB && (x == LAB || x == 0 || !(m->cases[y * LAB + x] >> VERS_GAUCHE & 1));
		fCouleur(0x3FA35C); if (h) ICI(o + (x + .5f) * PLI, .2f, o + y * PLI) fBoite(PLI + .14f, .42f, .16f);
		fCouleur(0x37925A); if (v) ICI(o + x * PLI, .2f, o + (y + .5f) * PLI) fBoite(.16f, .42f, PLI + .14f); }
	fBord(false); arbre(-6.3f, 0, -3.4f, 1.5f); arbre(6.2f, 0, -3, 1.6f); arbre(-6.6f, 0, .4f, 1.2f); arbre(6.7f, 0, 1, 1.2f); fleur(-5.4f, 0, 2.4f, 0xF45FAE); fleur(5.5f, 0, 2.6f, 0xFFFFFF);
	mLab = fFin();
}
static void nouveauxDecors(void) {
	// Coup d'œil : quatre formes épaisses, teintées à l'affichage
	fDebut(); fBord(true); fCouleur(0xFFFFFF); for (int i = 0; i < 10; i++) { float a = i * PI_F / 5, b = a + PI_F / 5, r = i & 1 ? .5f : 1.15f, q = i & 1 ? 1.15f : .5f, ax = sinf(a) * r, ay = cosf(a) * r, bx = sinf(b) * q, by = cosf(b) * q; uint32_t c[4] = {0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF}; fUni(true); fQuad((float[4][3]){{0, 0, .2f}, {bx, by, .2f}, {ax, ay, .2f}, {0, 0, .2f}}, c); fUni(false); fQuad((float[4][3]){{ax, ay, -.2f}, {ax, ay, .2f}, {bx, by, .2f}, {bx, by, -.2f}}, c); } mForme[0] = fFin();
	fDebut(); fBord(true); fCouleur(0xFFFFFF); fUni(true); fTourneX(PI_F / 2); fCylindre(1, 1, .4f, 28, true); mForme[1] = fFin();
	fDebut(); fBord(true); fUni(true); { uint32_t c[4] = {0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF}; float t[3][2]; for (int i = 0; i < 3; i++) { t[i][0] = sinf(-i * 2.0944f) * 1.2f; t[i][1] = cosf(i * 2.0944f) * 1.2f - .2f; } fQuad((float[4][3]){{t[0][0], t[0][1], .2f}, {t[1][0], t[1][1], .2f}, {t[2][0], t[2][1], .2f}, {t[0][0], t[0][1], .2f}}, c); fUni(false); for (int i = 0; i < 3; i++) { int k = (i + 1) % 3; fQuad((float[4][3]){{t[i][0], t[i][1], .2f}, {t[i][0], t[i][1], -.2f}, {t[k][0], t[k][1], -.2f}, {t[k][0], t[k][1], .2f}}, c); } } mForme[2] = fFin();
	fDebut(); fBord(true); fUni(true); fCouleur(0xFFFFFF); fBoite(1.7f, 1.7f, .4f); mForme[3] = fFin();
	fDebut(); fUni(true); quadri(-20, -14, 20, 14, -2.2f, 0x3B4A86); for (int i = 0; i < 40; i++) quadri(-10 + i * 37 % 40 * .5f, -6 + i * 23 % 24 * .5f, -9.9f + i * 37 % 40 * .5f, -5.9f + i * 23 % 24 * .5f, -2.1f, 0x6C7DC0); mTableau = fFin();
	// Va-et-vient : la maison, porte ouverte
	fDebut(); sol(-16, -8, 16, 7, 0, 0x8ED84F); sol(-16, 1.55f, 16, 2.75f, .01f, 0xE9D8A4); sol(-.6f, 1.05f, .6f, 1.6f, .012f, 0xE9D8A4); fBord(true); fCouleur(0xFFF1D6); ICI(-1.35f, 1.15f, 0) fBoite(1.6f, 2.3f, 2.1f); ICI(1.35f, 1.15f, 0) fBoite(1.6f, 2.3f, 2.1f); ICI(0, 1.98f, 0) fBoite(1.12f, .64f, 2.1f); fBord(false); fUni(true); quadri(-.6f, 0, .6f, 1.7f, -.7f, 0x3A2C4E); fUni(false);
	fBord(true); fCouleur(0xE0553F); for (int k = -1; k <= 1; k += 2) ICI(k * 1.16f, 2.95f, 0) { fTourneZ(-k * .56f); fBoite(2.85f, .2f, 2.7f); } fCouleur(0xFFF1D6); fBord(false); { uint32_t c[4] = {0xFFF1D6, 0xFFF1D6, 0xFFF1D6, 0xFFF1D6}; fQuad((float[4][3]){{-2.15f, 2.28f, 1.05f}, {2.15f, 2.28f, 1.05f}, {0, 3.55f, 1.05f}, {0, 3.55f, 1.05f}}, c); }
	fBord(true); fCouleur(0xB5552E); ICI(1.35f, 3.4f, -.3f) fBoite(.5f, 1.3f, .5f); fCouleur(0x9A6542); for (int k = -1; k <= 1; k += 2) ICI(k * .62f, .85f, 1.08f) fBoite(.13f, 1.7f, .12f); ICI(0, 1.74f, 1.08f) fBoite(1.37f, .13f, .12f); for (int k = -1; k <= 1; k += 2) { fCouleur(0xFFFFFF); ICI(k * 1.42f, 1.25f, 1.06f) fBoite(.82f, .82f, .08f); } fBord(false); fUni(true); for (int k = -1; k <= 1; k += 2) { quadri(k * 1.42f - .32f, .93f, k * 1.42f + .32f, 1.57f, 1.11f, 0xFFE08A); } fUni(false); fCouleur(0xFFFFFF); for (int k = -1; k <= 1; k += 2) { ICI(k * 1.42f, 1.25f, 1.115f) fBoite(.05f, .66f, .02f); ICI(k * 1.42f, 1.25f, 1.115f) fBoite(.66f, .05f, .02f); }
	arbre(-4.6f, 0, -1.6f, 1.7f); arbre(4.8f, 0, -1.9f, 1.9f); arbre(-7, 0, -2.4f, 1.5f); arbre(7.4f, 0, -2.4f, 1.4f); for (int i = 0; i < 6; i++) fleur(-2.2f + (i > 2 ? 2.6f : 0) + i * .3f, 0, 1.3f, i & 1 ? 0xF45FAE : 0xFFFFFF); mMaison = fFin();
	// Ruée vers l'Ouest : façade percée de huit fenêtres
	fDebut(); sol(-16, -6, 16, 8, 0, 0xEBCB8B); fUni(true); quadri(-4.2f, .2f, 4.2f, 4.3f, -.9f, 0x2A2140); fUni(false); fBord(true); fCouleur(0xC98A55); ICI(0, .2f, 0) fBoite(8.6f, .5f, .3f); ICI(0, 2.1f, 0) fBoite(8.6f, .62f, .3f); ICI(0, 4.35f, 0) fBoite(8.6f, .9f, .3f); fCouleur(0xB67844); for (int i = 0; i < 5; i++) ICI(-4 + i * 2, 2.2f, 0) fBoite(.7f, 4, .34f);
	fCouleur(0x9A6542); for (int r = 0; r < 2; r++) for (int i = 0; i < 4; i++) ICI(-3 + i * 2, r ? .46f : 2.42f, .22f) fBoite(1.5f, .12f, .3f); fCouleur(0xF0483E); ICI(0, 5.05f, .1f) fBoite(5, .75f, .24f); fCouleur(SOLEIL); for (int i = -3; i <= 3; i++) ICI(i * .68f, 5.05f, .25f) fSphere(.11f, 8, 5);
	fCouleur(0x4FAE35); for (int k = -1; k <= 1; k += 2) { ICI(k * 5.6f, .9f, .6f) fCapsule(.28f, 1.3f, 10); ICI(k * 5.6f + .5f, 1.1f, .6f) fCapsule(.17f, .5f, 8); ICI(k * 5.6f + .3f, .9f, .6f) fBoite(.4f, .24f, .24f); } fCouleur(0x9A6542); for (int k = -1; k <= 1; k += 2) ICI(k * 2.9f, .4f, 2) fCylindre(.36f, .36f, .8f, 12, true); mSaloon = fFin();
	for (int k = 0; k < 2; k++) { fDebut(); fBord(true); fCouleur(k ? 0xF45FAE : 0x3A3F55); ICI(0, .3f, 0) fCylindre(.34f, .44f, .6f, 12, true); fCouleur(k ? 0xF3C79B : 0xE0A070); ICI(0, .84f, 0) fSphere(.34f, 14, 10); if (k) { fCouleur(0xF2C14E); ICI(0, .96f, -.08f) fSphere(.35f, 12, 8); ICI(0, 1.32f, -.1f) fSphere(.15f, 8, 6); } else { fCouleur(0x5C3A22); ICI(0, 1.06f, 0) fCylindre(.6f, .6f, .06f, 16, true); ICI(0, 1.2f, 0) fCylindre(.26f, .32f, .28f, 14, true); }
		fBord(false); if (!k) { fUni(true); fCouleur(ENCRE); ICI(0, .87f, .03f) { fEchelle(1, .3f, 1); fSphere(.345f, 14, 8); } fUni(false); } else { fUni(true); fCouleur(0xC0463A); ICI(0, .70f, .29f) { fEchelle(1.3f, .5f, .5f); fSphere(.08f, 8, 5); } fUni(false); } fUni(true); for (int q = -1; q <= 1; q += 2) { fCouleur(k ? ENCRE : 0xFFFFFF); ICI(q * .12f, .88f, .33f) fSphere(k ? .045f : .06f, 7, 5); if (!k) { fCouleur(ENCRE); ICI(q * .11f, .87f, .375f) fSphere(.03f, 6, 4); } } if (k) mHabitant = fFin(); else mBandit = fFin(); }
	// Liane folle : falaise, rivière, rive graduée
	fDebut(); sol(-3, -7, 2.2f, 7, -.4f, 0x3FA9F0); sol(-1.6f, -7, -.2f, 7, -.39f, 0x67C1F6); fBord(true); fCouleur(0x8ED84F); ICI(-7, .4f, 0) fBoite(8.4f, .5f, 14); ICI(8.2f, .2f, 0) fBoite(12, .5f, 14); fCouleur(0xB57A4B); ICI(-7, -1, 0) fBoite(8.2f, 2.4f, 13.8f); ICI(8.2f, -1.2f, 0) fBoite(11.8f, 2.4f, 13.8f); fCouleur(0x7E5232); ICI(-1.5f, 5.6f, 0) { fTourneX(PI_F / 2); fCylindre(.2f, .2f, 13, 10, true); } ICI(-1.5f, 2.4f, -4.6f) fCylindre(.35f, .55f, 6.6f, 10, false); fCouleur(0x4FAE35); ICI(-1.5f, 6, -4.6f) fSphere(1.5f, 12, 8); ICI(-2.9f, 5.6f, -4.8f) fSphere(1.1f, 10, 7); ICI(0, 5.7f, -4.9f) fSphere(1.2f, 10, 7); fBord(false);
	for (int i = 1; i <= 5; i++) { fCouleur(i == 5 ? 0xF0483E : 0xFFFFFF); ICI(2.4f + i * 1.1f, .47f, 0) fBoite(.09f, .05f, 5.4f); } arbre(-5.5f, .6f, -3.5f, 1.9f); arbre(-7.4f, .6f, -2.2f, 1.6f); arbre(5.2f, .45f, -4.4f, 1.8f); arbre(8.4f, .45f, -4.2f, 2); mJungle = fFin();
	fDebut(); fBord(true); fCouleur(0x5E9E3A); ICI(0, -1.7f, 0) fCylindre(.06f, .06f, 3.4f, 7, false); for (int i = 0; i < 4; i++) ICI(i & 1 ? .1f : -.1f, -.6f - i * .75f, 0) { fEchelle(1.5f, .6f, .6f); fSphere(.1f, 6, 4); } mLiane = fFin();
	// Photo souvenir : le studio et le modèle ; la bouche est à part, elle s'étire
	fDebut(); sol(-12, -4, 12, 8, 0, 0xB98AE0); for (int i = -9; i <= 9; i++) { fCouleur(i & 1 ? 0xE0445E : 0xC83450); ICI(i * .95f, 3, -3) { fEchelle(1, 1, .5f); fCylindre(.56f, .56f, 9, 8, false); } } fBord(true); for (int k = -1; k <= 1; k += 2) { fCouleur(0x3C4763); ICI(k * 3.9f, 1.6f, -.6f) fCylindre(.06f, .1f, 3.2f, 8, false); ICI(k * 3.8f, 3.35f, -.5f) { fTourneZ(k * .9f); fCylindre(.3f, .5f, .6f, 12, true); } fUni(true); fCouleur(0xFFF6C8); ICI(k * 3.5f, 3.12f, -.4f) fSphere(.34f, 10, 7); fUni(false); } mStudio = fFin();
	fDebut(); fBord(true); fCouleur(0x2F9BE0); ICI(0, .55f, 0) fCapsule(.95f, .5f, 18); fCouleur(0xFFD23F); ICI(0, 2.15f, 0) fSphere(1.25f, 24, 16); fCouleur(0x9257E8); ICI(0, 3.28f, 0) { fTourneZ(.12f); fCylindre(1.05f, 1.05f, .1f, 24, true); fPlace(0, .4f, 0); fCylindre(.62f, .68f, .75f, 20, true); } fBord(false); fUni(true); for (int k = -1; k <= 1; k += 2) { fCouleur(0xFFFFFF); ICI(k * .42f, 2.5f, 1.05f) { fEchelle(1, 1.25f, .45f); fSphere(.24f, 12, 8); } fCouleur(ENCRE); ICI(k * .40f, 2.48f, 1.15f) { fEchelle(1, 1.2f, .5f); fSphere(.12f, 9, 6); } fCouleur(0xFF9E6B); ICI(k * .82f, 1.98f, .86f) { fEchelle(1, .7f, .4f); fSphere(.2f, 9, 6); } } mModele = fFin();
	fDebut(); fUni(true); { for (int i = 0; i < 14; i++) { float a = PI_F * i / 14, b = PI_F * (i + 1) / 14; uint32_t c[4] = {0x7A1F33, 0x7A1F33, 0x7A1F33, 0x7A1F33}, l[4] = {0xFF7A9A, 0xFF7A9A, 0xFF7A9A, 0xFF7A9A}; fQuad((float[4][3]){{0, 0, 0}, {-cosf(a), -sinf(a), 0}, {-cosf(b), -sinf(b), 0}, {0, 0, 0}}, c); fQuad((float[4][3]){{0, -.55f, .01f}, {-cosf(a) * .55f, -.55f - sinf(a) * .38f, .01f}, {-cosf(b) * .55f, -.55f - sinf(b) * .38f, .01f}, {0, -.55f, .01f}}, l); } quadri(-.86f, -.2f, .86f, 0, .015f, 0xFFFFFF); } mBouche = fFin();
	// Ressort : hauteur 1, étiré à l'affichage
	fDebut(); fBord(true); fCouleur(0xC9D3E0); for (int i = 0; i < 6; i++) ICI(0, .08f + i * .165f, 0) { fTourneX(PI_F / 2 + .16f); fTore(.27f, .05f, 5, 14, 2 * PI_F); } mRessort = fFin();
	// Tour de cadeaux
	fDebut(); fBord(true); fCouleur(0xFFFFFF); fBoite(1, 1, 1); mCadeau = fFin(); fDebut(); fCouleur(0xFFFFFF); fBoite(.16f, 1.02f, 1.03f); fBoite(1.01f, .2f, 1.03f); mRuban = fFin();
}
static void decors2(void); static void decors4(void);
void scInit(void) {
	nouveauxDecors(); decors2(); decors4();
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
void scFin(void) { Maille *l[] = {&mCiel, &mIle, &mNuage, &mScene, &mBord, &mPilier, &mFeu, &mTotem, &mJardin, &mTaupe, &mCouloir, &mTable, &mGobelet, &mBalle, &mTremplin, &mPodium, &mSocle, &mLab, &mForme[0], &mForme[1], &mForme[2], &mForme[3], &mTableau, &mMaison, &mSaloon, &mBandit, &mHabitant, &mJungle, &mLiane, &mStudio, &mModele, &mBouche, &mRessort, &mCadeau, &mRuban}; for (unsigned i = 0; i < sizeof l / sizeof *l; i++) fLibere(l[i]); }

// ───────────── Avatars ─────────────
static void prepare(Pion *p, const Avatar *a, bool bot) {
	if (p->pret && !memcmp(&p->av, a, sizeof *a) && p->bot == bot && p->c1 == teinte(a->corps) && p->c2 == teinte(a->accent)) return;
	p->c1 = teinte(a->corps); p->c2 = teinte(a->accent);
	fLibere(&p->m); fLibere(&p->dodo); p->m = avatarMaille(a, bot, false); p->av = *a; p->bot = bot; if (!p->pret) { p->taille = 0; p->tt = 1; } p->pret = true;
}
void scOublie(void) { for (int i = P.n; i < MAXJ; i++) if (pi[i].pret) { fLibere(&pi[i].m); fLibere(&pi[i].dodo); pi[i].pret = false; } }
static void va(int i, float x, float y, float z, float ry) { Pion *p = &pi[i]; p->tx = x; p->ty = y; p->tz = z; p->tr = ry; p->vu = true; if (tSc == 0) { p->x = x; p->y = y; p->z = z; p->ry = ry; } }
static float rangee(int k, int n) { float e = fminf(1.25f, 7.6f / n); return (k - (n - 1) / 2.f) * e; }

static bool direct(void);
static uint32_t coulJ(int i); static void dessinePion(const Pion *p, int i, bool ombre);
#include "scenes2.h"
#include "scenes3.h"
#include "scenes4.h"
static int bonneScene(void) {
	if (ecran == A_EDIT || ((ecran == A_FICHE || ecran == A_SUCCES) && fiche >= 0)) return SC_EDIT;
	if (ecran != A_PARTIE || (P.enLigne && LG.autre)) return SC_ILE;
	if (P.etape == ET_PODIUM) return SC_PODIUM;
	if (P.etape == ET_TABLE && P.mode == MO_PLATEAU && P.pl.nc) return SC_COURSE;
	if (P.etape == ET_TABLE && !P.tb.secret) { if (P.mode == MO_ILE) return SC_SPIRALE; if (P.mode == MO_KERMESSE) return SC_FOIRE; if (P.mode == MO_VOYAGE || P.mode == MO_BATEAU || P.mode == MO_TRIOS || (P.mode == MO_DESSIN && P.tb.phase != DE_CHOIX)) return SC_RIEN; }
	if (P.etape == ET_RESULTATS || P.etape == ET_TABLE) return SC_PLATEAU;
	switch (P.m.id) { case MG_TAUPES: return SC_JARDIN; case MG_ESCALIER: return SC_ESCALIER; case MG_GOBELETS: return SC_GOBELETS; case MG_TREMPLIN: return SC_TREMPLIN; case MG_LABYRINTHE: return P.etape == ET_JEU || labPret ? SC_LAB : SC_PLATEAU; case MG_COUPDOEIL: return SC_FORMES; case MG_VAETVIENT: return SC_MAISON; case MG_BANDITS: return SC_SALOON; case MG_LIANE: return SC_LIANE; case MG_PHOTO: return SC_PHOTO; case MG_RESSORT: return SC_RESSORT; case MG_CADEAUX: return SC_CADEAUX; default: return scene2(P.m.id); }
}
static float hautPilier(int i) {
	const Mini *m = &P.m; if (P.etape == ET_RESULTATS) { if (!P.participe[i]) return .06f; int der = 0; for (int k = 0; k < P.n; k++) if (P.place[k] > der) der = P.place[k]; return .25f + 1.45f * (der ? 1 - (float)P.place[i] / der : 1); }
	if (P.etape == ET_TABLE && P.mode == MO_SOLO) return P.j[i].bot ? .12f : .28f + 1.3f * P.j[i].score / modeOption(&P);
	if (P.etape != ET_JEU) return .28f;
	if (m->id == MG_CALCUL || m->id == MG_COULEURS) { int mx = m->id == MG_CALCUL ? 12 : 24; for (int k = 0; k < P.n; k++) if (m->score[k] > mx) mx = m->score[k]; return .28f + 1.7f * m->score[i] / mx; }
	return .28f;
}
static float liA[MAXJ], liZ[MAXJ], tourX[MAXJ], monte; static int tourA = -1;      // liane ou ressort de chacun ; tours de cadeaux
static bool direct(void) { return scene == SC_TREMPLIN || scene == SC_LIANE || scene == SC_RESSORT || scene == SC_HAIES || (scene == SC_COURSE && P.tb.phase == PL_BOUGE) || (scene == SC_SPIRALE && P.tb.phase == IL_BOUGE) || (scene == SC_FOIRE && P.tb.phase == KE_BOUGE); }         // positions calculées à chaque image, sans lissage
void scMaj(float dt) {
	int n = bonneScene(); if (n != scene) { scene = n; tSc = 0; } const Mini *m = &P.m; int h = partieHumain(&P);
	bool seul = !P.n && (ecran == A_LIGNE || ecran == A_SANSFIL) && S.nProfils; nPi = P.n ? P.n : seul ? 1 : ecran == A_TITRE ? 4 : 0;
	for (int i = 0; i < nPi; i++) { if (P.n) prepare(&pi[i], &P.j[i].av, P.j[i].bot); else prepare(&pi[i], seul ? &S.p[J.moi].av : &FIGURANTS[i], false); pi[i].vu = false; pi[i].tt = 1; pi[i].penche *= 1 - fminf(1, dt * 8); }
	Camera c = {0, 2.5f, 8.2f, 0, 1.25f, 0, 38};
	switch (scene) {
		case SC_ILE: for (int i = 0; i < nPi; i++) { float a = nPi > 1 ? -1.05f + 2.1f * i / (nPi - 1) : 0; va(i, sinf(a) * 3.1f, 0, .2f + cosf(a) * 1.5f, a * .35f); } c = (Camera){sinf(temps * .23f) * 1.4f, 2.4f, 8.6f, 0, 1.55f, 0, 35}; break;
		case SC_EDIT: { const Avatar *a = ecran == A_EDIT ? &avEdit : &P.j[fiche].av; prepare(&pe, a, ecran != A_EDIT && P.j[fiche].bot); pe.tt = 1; pe.ry = sinf(temps * .9f) * .75f; c = (Camera){0, 1.15f, 3.3f, 0, .66f, 0, 36}; break; }
		case SC_PLATEAU: { int k = 0, nb = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i]; for (int i = 0; i < P.n; i++) if (P.participe[i]) { { float X = rangee(k++, nb), ry = 0; if (P.etape == ET_TABLE && P.mode == MO_BATAILLE) { int q = 0; for (int z = 0; z < i; z++) q += P.tb.equipe[z] == P.tb.equipe[i]; X = (P.tb.equipe[i] ? 1 : -1) * (1.1f + q * .95f) + P.tb.valeur * .25f; ry = P.tb.equipe[i] ? -.6f : .6f; } va(i, X, hautPilier(i), 0, ry); if (P.etape == ET_TABLE && (P.tb.aQui == i || (P.mode == MO_ROUE && P.tb.vedette == i))) { if (pi[i].saut <= 0 && fmodf(temps, 1.3f) < .06f) pi[i].saut = .7f; } } if (P.etape == ET_RESULTATS) { bool bas = P.gain[i] < 0; pi[i].penche += ((bas ? .22f : 0) - pi[i].penche) * fminf(1, dt * 9); } }
			float d = fmaxf(6.4f, (fminf(1.25f, 7.6f / nb) * (nb - 1) + 1.9f) / 1.10f); if (m->id == MG_DEGAINE && P.etape != ET_RESULTATS && P.etape != ET_TABLE) c = (Camera){0, 2.1f, fmaxf(d, 7) + .3f, 0, 1.62f, 0, 38}; else c = (Camera){0, 2.3f, d, 0, P.etape == ET_RESULTATS ? 1.5f : 1.38f, 0, 38}; break; }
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
		case SC_LAB: { if (P.etape == ET_JEU || !labPret) labMaille(); for (int i = 0; i < P.n; i++) if (P.participe[i] && (P.etape != ET_JEU || m->joue[i])) { float o = -4 * PLI, a = i * 2.4f, e = i == h ? 0 : .17f; va(i, o + m->px[i] * PLI + sinf(a) * e, 0, o + m->py[i] * PLI + cosf(a) * e, 0); pi[i].tt = i == h ? .85f : .66f; if (m->arrive[i]) pi[i].ty = .001f; } c = (Camera){0, 10.2f, 6.4f, 0, 0, .55f, 44}; break; }
		case SC_FORMES: c = (Camera){0, 0, 9.4f, 0, 0, 0, 40}; break;
		case SC_MAISON: for (int i = 0; i < 4; i++) { prepare(&fig[i], &FIGURANTS[i], false); fig[i].taille = 1.1f; } c = (Camera){0, 2.6f, 9.2f, 0, 1.55f, .4f, 40}; break;
		case SC_SALOON: c = (Camera){0, 2.7f, 9.6f, 0, 2.35f, 0, 40}; break;
		case SC_LIANE: case SC_RESSORT: { bool li = scene == SC_LIANE; int k = 0, nb = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i] && (P.etape != ET_JEU || m->joue[i]);
			for (int i = 0; i < P.n; i++) { if (!P.participe[i] || (P.etape == ET_JEU && !m->joue[i])) continue; float r = nb > 1 ? k++ / (float)(nb - 1) : .5f, x, y, z, pen = 0; bool course = P.etape == ET_JEU && m->phase != TR_PRET; int t = course ? (int)(m->t - m->depart) : 0, ap = course && m->appui[i] >= 0 ? m->appui[i] : -1, sc = pointsAppui(m, ap); if (course && m->phase == TR_RESULTAT && t > dureeAppui(m)) t = dureeAppui(m); int q = ap >= 0 ? ap : t; float f = ap >= 0 ? borne((t - ap) / 1000.f, 0, 1) : 0;
				if (li) { z = i == h ? 2.6f : 1.9f - 4.2f * r; float a = lianeAngle(q, m->cible > 100 ? m->cible : 2000), x0 = -1.5f + sinf(a) * 3.3f, y0 = 5.6f - cosf(a) * 3.3f - .7f; liA[i] = ap >= 0 ? lianeAngle(t, m->cible) * .8f : a; liZ[i] = z; bool eau = sc < 25; float x1 = eau ? borne(x0 + .8f, -2.2f, 1.5f) : 2.4f + sc * .055f, y1 = eau ? -1.2f : .45f; x = x0 + (x1 - x0) * f; y = y0 + (y1 - y0) * f * f + (eau ? .3f : 1) * sinf(f * PI_F); pen = eau ? -f * 2.4f : sinf(f * PI_F) * -.4f; if (ap < 0) pen = a * .4f; }
				else { x = rangee(nb > 1 ? k - 1 : 0, nb); z = 0; float b = ressortHaut(m, q); if (!course) b = .5f; if (ap >= 0) b *= 1 - lisse(f * 3); liA[i] = .35f + 1.1f * b; float y0 = .3f + .35f + 1.1f * ressortHaut(m, q), top = sc / 175.f * 2.5f; y = f > 0 ? fmaxf(y0 * (1 - f) + (.3f + liA[i]) * f + top * 4 * f * (1 - f), .3f + liA[i]) : .3f + liA[i]; }
				va(i, x, y, z, li ? PI_F * .32f : 0); pi[i].x = x; pi[i].y = y; pi[i].z = z; pi[i].penche = pen; pi[i].tt = li ? 1.35f : nb > 6 ? .85f : 1; }
			c = li ? (Camera){1.7f, 4.3f, 15.5f, 1.7f, 2.7f, 0, 38} : (Camera){0, 2.9f, 9.4f, 0, 2.15f, 0, 40}; break; }
		case SC_PHOTO: { int k = 0; for (int i = 0; i < P.n; i++) if (P.participe[i]) { int d = k++, c1 = d & 1 ? 1 : -1; va(i, c1 * (2.5f + (d / 2) * .8f), 0, .4f + (d / 2) * .5f, -c1 * 1.1f); pi[i].tt = .95f; } c = (Camera){0, 2.35f, 8.4f, 0, 1.95f, 0, 36}; break; }
		case SC_CADEAUX: { int g = h; for (int i = 0; g < 0 && i < P.n; i++) if (P.participe[i]) g = i; int haut = P.etape == ET_JEU && g >= 0 ? m->tours[g].nb : 0; tourA = g; float y = fmaxf(0, (haut - 3) * .44f); monte += (y - monte) * fminf(1, dt * 4); int k = 0; for (int i = 0; i < P.n; i++) if (P.participe[i] && i != g) { int d = k++, c1 = d & 1 ? 1 : -1; tourX[i] = c1 * (3.05f + (d / 2) * 1.05f); } if (g >= 0) { va(g, -2.1f, monte > .02f ? monte : 0, 1.1f, .5f); } c = (Camera){0, 2.9f + monte, 9, 0, 1.75f + monte, 0, 38}; break; }
		case SC_COURSE: courseMaj(&c, dt); break; case SC_SPIRALE: case SC_FOIRE: maj4(&c, dt, scene); break;
		case SC_ESPACE: case SC_FUSEE: case SC_PAIN: case SC_HAIES: case SC_ESCARGOTS: case SC_BOITES: case SC_PAS: case SC_BUT: case SC_COFFRES: case SC_FOULE: maj2(&c, dt, h); break;
		case SC_PODIUM: { static const float X[3] = {0, -1.45f, 1.45f}, Y[3] = {1.5f, 1, .6f}; int pris[3] = {0}, reste = 0, autres = 0; for (int i = 0; i < P.n; i++) autres += P.rang[i] > 2 || (P.rang[i] > 0 && 0);
			for (int i = 0; i < P.n; i++) { int r = P.rang[i]; if (r <= 2) { int q = pris[r]++; float dx = q ? (q & 1 ? .5f : -.5f) : 0; va(i, X[r] + dx, Y[r], q * -.1f, 0); } else { va(i, (reste & 1 ? 1 : -1) * (2.8f + (reste / 2) * .75f), 0, .6f + (reste / 2) * .3f, 0); reste++; pi[i].penche += (.16f - pi[i].penche) * fminf(1, dt * 9); } }
			(void)autres; float a = sinf(temps * .35f) * .32f; float d = P.n > 5 ? 11 : 9; c = (Camera){sinf(a) * d, 3.1f, cosf(a) * d, 0, 1.35f, 0, 36}; break; }
	}
	for (int i = 0; i < nPi; i++) { Pion *p = &pi[i]; if (!p->vu) continue; float k = fminf(1, dt * (scene == SC_ESCALIER ? 5 : 8)); 
		if (!direct()) { p->x += (p->tx - p->x) * k; p->y += (p->ty - p->y) * k; p->z += (p->tz - p->z) * k; } p->ry += (p->tr - p->ry) * k; p->taille += (p->tt - p->taille) * fminf(1, dt * 9);
		if (ecran == A_PARTIE && P.etape == ET_JEU && m->flashA[i] != p->vuFlash) { p->vuFlash = m->flashA[i]; if (m->flash[i] > 0 && !direct()) p->saut = 1; }
		if (scene == SC_PODIUM && !P.perdu && P.gagnant[i] && p->saut <= 0) p->saut = 1;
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
	C3D_Mtx m; Mtx_Identity(&m); Mtx_Translate(&m, p->x, y, p->z, true); Mtx_RotateY(&m, p->ry, true); if (p->penche) { if (direct() && scene != SC_COURSE && scene != SC_SPIRALE && scene != SC_FOIRE) { Mtx_Translate(&m, 0, .5f, 0, true); Mtx_RotateX(&m, -p->penche, true); Mtx_Translate(&m, 0, -.5f, 0, true); } else Mtx_RotateZ(&m, p->penche, true); }
	Mtx_Scale(&m, s * (2 - ec), s * ec, s * (2 - ec)); rMaille(&p->m, &m, 0xFFFFFF, 1, scene == SC_EDIT ? .014f : .026f);
}
static uint32_t coulJ(int i) { return teinte(P.j[i].av.corps); }
void scDessine(float iod) {
	if (scene == SC_RIEN) return;
	const Mini *m = &P.m; bool jeu = ecran == A_PARTIE && P.etape == ET_JEU; rVue(&camV, iod); C3D_Mtx q;
	bool nuit = scene == SC_PLATEAU || scene == SC_PODIUM; q = pose(camV.x, 0, camV.z, 0, 1); if (scene != SC_GOBELETS && scene != SC_FORMES && scene != SC_PHOTO && scene != SC_ESPACE && scene != SC_FUSEE && scene != SC_PAIN && scene != SC_FOULE) rMaille(&mCiel, &q, nuit ? 0x86A6F0 : 0xFFFFFF, 1, 0);
	if (scene == SC_ILE || scene == SC_ESCALIER || scene == SC_MAISON || scene == SC_LIANE || scene == SC_RESSORT || scene == SC_CADEAUX || scene == SC_HAIES || scene == SC_ESCARGOTS || scene == SC_PAS || scene == SC_TREMPLIN || scene == SC_EDIT) for (int i = 0; i < 4; i++) { float x = fmodf(i * 9.3f + temps * (.25f + i * .05f), 36) - 18; q = pose(x + camV.vx, (scene == SC_ILE ? 4.2f : 6) + (i * 37 % 5) * .75f, -15 - i * 1.5f, 0, .9f + i * .18f); rMaille(&mNuage, &q, 0xFFFFFF, .92f, 0); }
	switch (scene) {
		case SC_ILE: q = pose(0, sinf(temps * .8f) * .05f, 0, 0, 1); rMaille(&mIle, &q, 0xFFFFFF, 1, .03f); break;
		case SC_EDIT: q = pose(0, 0, 0, temps * .3f, 1); rMaille(&mSocle, &q, 0xFFFFFF, 1, .014f); dessinePion(&pe, 0, true); return;
		case SC_PLATEAU: { q = pose(0, 0, 0, 0, 1); rMaille(&mScene, &q, P.etape == ET_RESULTATS ? 0x4F7BE8 : P.etape == ET_TABLE ? COUL_MODE[P.mode] : COUL_MINI[m->id], 1, 0); rMaille(&mBord, &q, 0xFFFFFF, 1, .03f);
			for (int i = 0; i < P.n; i++) if (pi[i].vu) { Pion *p = &pi[i]; Mtx_Identity(&q); Mtx_Translate(&q, p->x, p->y, p->z, true); float l = fminf(1, 7.6f / 1.25f / P.n * 1.0f + .12f); Mtx_Scale(&q, l, fmaxf(.05f, p->y), l); rMaille(&mPilier, &q, melange(coulJ(i), 0xFFFFFF, .25f), 1, .03f); }
			if (m->id == MG_DEGAINE && P.etape != ET_RESULTATS && P.etape != ET_REGLES && P.etape != ET_TABLE) { bool go = jeu && m->phase == DEG_GO; q = pose(0, .5f, -2, 0, 1); rMaille(&mTotem, &q, 0xFFFFFF, 1, .03f); q = pose(0, 2.95f, -1.68f, 0, go ? 1.15f + .1f * sinf(temps * 20) : 1); rMaille(&mFeu, &q, go ? 0x38E06F : jeu && m->phase == DEG_FIN ? 0x8A93A8 : 0xFF5A3C, 1, .03f); } break; }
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
		case SC_COURSE: courseDessine(); break; case SC_SPIRALE: case SC_FOIRE: dessine4(scene); break;
		case SC_ESPACE: case SC_FUSEE: case SC_PAIN: case SC_HAIES: case SC_ESCARGOTS: case SC_BOITES: case SC_PAS: case SC_BUT: case SC_COFFRES: case SC_FOULE: if (dessine2(jeu)) return; break;
		case SC_LAB: q = pose(0, 0, 0, 0, 1); rMaille(&mLab, &q, 0xFFFFFF, 1, .03f); break;
		case SC_FORMES: { q = pose(0, 0, 0, 0, 1); rMaille(&mTableau, &q, 0xFFFFFF, 1, 0); static const uint32_t C[6] = {0xF0483E, 0x4FA3F0, 0x2DB866, SOLEIL, 0xF45FAE, 0xFF8A1F};
			if (!jeu || m->phase == CO_REPOND) { for (int k = 0; k < 4; k++) if (!jeu || k == m->demande) { Mtx_Identity(&q); Mtx_Translate(&q, jeu ? 0 : (k - 1.5f) * 2.1f, jeu ? .1f : 0, 0, true); Mtx_RotateY(&q, sinf(temps * 1.6f + k) * .5f, true); float e = jeu ? 1.25f : .75f; Mtx_Scale(&q, e, e, e); rMaille(&mForme[k], &q, jeu ? 0xFFFFFF : C[k], 1, .02f); } return; }
			for (int i = 0; i < m->nFormes; i++) { const Forme *f = &m->formes[i]; bool d = m->phase == CO_REVELE; if (d && f->genre != m->demande) continue; float a = d ? 1 : borne((3500 - (float)reste(m->finPhase, m->t) - i * 25) / 200.f, 0, 1), z = (i * 7 % 5 - 2) * .42f, e = f->taille / 100.f * .33f * (a + .35f * sinf(a * PI_F)) * (d ? 1.12f + .1f * sinf(temps * 7) : 1); if (e < .01f) continue; float k = (9.4f - z) / 9.4f; Mtx_Identity(&q); Mtx_Translate(&q, (f->x - 50) * .102f * k, (50 - f->y) * .047f * k + .05f, z, true); Mtx_RotateZ(&q, f->genre == 1 ? 0 : sinf(i * 2.1f) * .3f, true); Mtx_Scale(&q, e, e, e); rMaille(&mForme[f->genre & 3], &q, C[f->coul % 6], 1, .03f); }
			return; }
		case SC_MAISON: { q = pose(0, 0, 0, 0, 1); rMaille(&mMaison, &q, 0xFFFFFF, 1, .03f); static struct { uint32_t a; int8_t n; bool sort; uint8_t f; } mar[10]; static uint32_t vuA; static int im, suiv_; if (!jeu || m->phase != CO_MONTRE) { if (!jeu || m->phase == CO_REPOND) memset(mar, 0, sizeof mar), vuA = 0; if (!jeu) return; }
			if (m->mouv && m->mouvA != vuA) { vuA = m->mouvA; im = (im + 1) % 10; mar[im].a = m->mouvA; mar[im].n = m->demande; mar[im].sort = m->sort; mar[im].f = suiv_; suiv_ = (suiv_ + m->demande) % 4; }
			for (int i = 0; i < 10; i++) if (mar[i].a) for (int k = 0; k < mar[i].n; k++) { float t = ((float)m->t - mar[i].a) / 1000 - k * .16f; if (t < 0 || t > 1.05f) continue; Pion p = fig[(mar[i].f + k) & 3]; float u = mar[i].sort ? t : 1.05f - t, d = u * 7.6f; bool s = mar[i].sort; if (u < .22f) { p.x = 0; p.z = -.55f + u / .22f * 2.7f; p.ry = s ? 0 : PI_F; } else { p.x = (s ? 1 : -1) * (d - 1.67f); p.z = 2.15f; p.ry = PI_F / 2; } p.y = fabsf(sinf(t * 14 + k)) * .16f; p.saut = 0; p.penche = 0; p.pret = true; dessinePion(&p, i, true); }
			if (m->phase == CO_REVELE) for (int k = 0; k < m->reponse && k < 14; k++) { Pion p = fig[k & 3]; float a = borne((3000 - (float)reste(m->finPhase, m->t) - k * 90) / 200.f, 0, 1); if (a <= 0) continue; int l = m->reponse > 7 ? 7 : m->reponse; p.x = (k % 7 - (l - 1) / 2.f) * 1.05f; p.z = 2.3f + k / 7 * .9f; p.y = fabsf(sinf(temps * 5 + k)) * .15f; p.ry = 0; p.taille = a; p.saut = p.penche = 0; dessinePion(&p, k, true); }
			return; }
		case SC_SALOON: q = pose(0, 0, 0, 0, 1); rMaille(&mSaloon, &q, 0xFFFFFF, 1, .03f);
			for (int k = 0; k < (jeu ? MAXTAUPES : 3); k++) { Taupe d = {true, k, k == 0 ? 1 : k == 1 ? 6 : 3, k == 2, 0, ~0u, {0}}; const Taupe *t = jeu ? &m->taupes[k] : &d; if (!t->on) continue; int h = partieHumain(&P); float mo = jeu ? lisse((m->t - t->de) / 130.f) : 1; if (jeu && m->t > t->a) mo = 1 - lisse((m->t - t->a) / 130.f); bool ko = jeu && h >= 0 && m->tapee[h][t->id]; if (ko) mo *= .5f; if (mo < .03f) continue;
				Mtx_Identity(&q); Mtx_Translate(&q, -3 + (t->trou % 4) * 2, t->trou < 4 ? 2.42f : .46f, -.32f, true); Mtx_RotateZ(&q, ko ? .5f : sinf(temps * 4 + k) * .06f, true); Mtx_Scale(&q, .95f, .95f * mo, .95f); rMaille(t->doree ? &mHabitant : &mBandit, &q, 0xFFFFFF, 1, .025f); }
			return;
		case SC_LIANE: q = pose(0, 0, 0, 0, 1); rMaille(&mJungle, &q, 0xFFFFFF, 1, .035f); for (int i = 0; i < nPi; i++) if (pi[i].vu) { Mtx_Identity(&q); Mtx_Translate(&q, -1.5f, 5.6f, liZ[i], true); Mtx_RotateZ(&q, liA[i], true); rMaille(&mLiane, &q, 0xFFFFFF, 1, .025f); } break;
		case SC_PHOTO: { q = pose(0, 0, 0, 0, 1); rMaille(&mStudio, &q, 0xFFFFFF, 1, .03f); int h = partieHumain(&P); float v = 8; if (jeu && m->phase == TR_COURSE) v = sourire(m, m->t - m->depart); else if (jeu && m->phase == TR_RESULTAT) v = h >= 0 ? (m->appui[h] >= 0 ? sourire(m, m->appui[h]) : 5) : 100; else if (!jeu) v = 100; v /= 100;
			float s = 1 + .012f * sinf(temps * 3); q = pose(0, .1f, 0, sinf(temps * .7f) * .06f, 1); Mtx_Scale(&q, 1, s, 1); rMaille(&mModele, &q, 0xFFFFFF, 1, .035f); Mtx_Translate(&q, 0, 1.9f + v * .1f, 1.262f, true); Mtx_RotateX(&q, -.02f, true); Mtx_Scale(&q, .22f + .5f * v, .035f + .62f * v, 1); rMaille(&mBouche, &q, 0xFFFFFF, 1, 0); break; }
		case SC_RESSORT: q = pose(0, 0, 0, 0, 1); rMaille(&mScene, &q, COUL_MINI[MG_RESSORT], 1, 0); rMaille(&mBord, &q, 0xFFFFFF, 1, .03f); for (int i = 0; i < nPi; i++) if (pi[i].vu) { Mtx_Identity(&q); Mtx_Translate(&q, pi[i].x, .3f, 0, true); { C3D_Mtx b = q; Mtx_Scale(&b, .8f, .3f, .8f); rMaille(&mPilier, &b, coulJ(i), 1, .03f); } Mtx_Scale(&q, 1, liA[i], 1); rMaille(&mRessort, &q, 0xFFFFFF, 1, .02f); } break;
		case SC_CADEAUX: { static const uint32_t C[6] = {0xF0483E, 0x4FA3F0, 0x2DB866, 0xF45FAE, 0x9257E8, 0xFF8A1F}; q = pose(0, 0, 0, 0, 1); rMaille(&mScene, &q, COUL_MINI[MG_CADEAUX], 1, 0); rMaille(&mBord, &q, 0xFFFFFF, 1, .03f);
			for (int i = 0; i < P.n; i++) if (P.participe[i]) { bool g = i == tourA; const Tour *o = &m->tours[i]; float e = g ? 1 : .3f, X = g ? 0 : tourX[i], Y = g ? .3f : .45f + monte, Z = g ? 0 : -.6f, eh = g ? .44f : .19f;
				Mtx_Identity(&q); Mtx_Translate(&q, X, Y, Z, true); Mtx_Scale(&q, (g ? 2.2f : .8f) / .94f, Y, g ? 1.3f : .8f); rMaille(&mPilier, &q, coulJ(i), 1, .03f); if (!jeu || (!m->joue[i] && !o->nb)) continue;
				for (int k = 1; k <= o->nb; k++) { if (g && (k - 1) * .44f < monte - 1.6f) continue; float a = o->b[k][0] / 10.f, b = o->b[k][1] / 10.f, ch = k == o->nb && m->t - m->flashA[i] < 140 ? (1 - (m->t - m->flashA[i]) / 140.f) * .9f * e : 0; Mtx_Identity(&q); Mtx_Translate(&q, X + ((a + b) / 2 - 50) * .05f * e, Y + (k - .5f) * eh + ch, Z, true); Mtx_Scale(&q, (b - a) * .05f * e, eh, g ? 1 : .5f); rMaille(&mCadeau, &q, C[(k + i) % 6], 1, .025f); if (g) rMaille(&mRuban, &q, SOLEIL, 1, 0); }
				if (g && !o->fini && m->t >= o->nait && m->t < m->fin) { float l = (o->b[o->nb][1] - o->b[o->nb][0]) * .005f, x = (cadeauCentre(o->nb, m->t - o->nait) - 500) * .005f, y = Y + (o->nb + .5f) * eh + .95f; Mtx_Identity(&q); Mtx_Translate(&q, x, y, 0, true); Mtx_RotateZ(&q, sinf(temps * 5) * .03f, true); Mtx_Scale(&q, l, eh, 1); rMaille(&mCadeau, &q, C[(o->nb + 1 + i) % 6], 1, .025f); rMaille(&mRuban, &q, SOLEIL, 1, 0); rOmbre(x, Y + o->nb * eh, 0, l * .45f, .8f); } }
			if (tourA >= 0 && pi[tourA].vu && monte > .02f) { Mtx_Identity(&q); Mtx_Translate(&q, pi[tourA].x, pi[tourA].y, pi[tourA].z, true); Mtx_Scale(&q, .8f, fmaxf(.05f, pi[tourA].y), .8f); rMaille(&mPilier, &q, coulJ(tourA), 1, .03f); } break; }
		case SC_PODIUM: q = pose(0, 0, 0, 0, 1); rMaille(&mScene, &q, 0xF0483E, 1, 0); rMaille(&mBord, &q, 0xFFFFFF, 1, .03f); rMaille(&mPodium, &q, 0xFFFFFF, 1, .025f); break;
	}
	for (int i = 0; i < nPi; i++) if (pi[i].vu) dessinePion(&pi[i], i, !direct() || scene == SC_COURSE || scene == SC_SPIRALE || scene == SC_FOIRE);
	bool tic = P.etape == ET_TABLE && (P.mode == MO_TICTAC || (P.mode == MO_MOTS && P.tb.phase == MT_JOUE)); int port = tic ? P.tb.aQui : jeu && m->id == MG_BOMBE ? m->porteur : -1, chal = tic ? P.tb.chaleur : m->chaleur;
	if (scene == SC_PLATEAU && port >= 0 && pi[port].vu) { static float bx, by; Pion *p = &pi[port]; bx += (p->x - bx) * .22f; by += (p->y + 1.75f - by) * .22f; float e = 1.15f + .16f * sinf(temps * (6 + chal * 9)); q = pose(bx, by + fabsf(p->x - bx) * .25f, .1f, sinf(temps * 2) * .5f, e); rMaille(&mPatate, &q, chal == 2 && fmodf(temps, .24f) < .12f ? 0xFF7A6A : 0xFFFFFF, 1, .03f); }
	if (tic && P.tb.phase == TI_BOUM && P.tb.seul >= 0 && pi[P.tb.seul].vu) { float f = borne((P.t - P.tb.debut) / 700.f, 0, 1); if (f < 1) feu(pi[P.tb.seul].x, pi[P.tb.seul].y + 1.2f, .3f, .3f + f * 1.6f, 0xFF8A1F, 1 - f); }
	if (scene == SC_PLATEAU && jeu && m->id == MG_BOMBE && m->victime >= 0 && pi[m->victime].vu) { float f = borne((m->t - m->depart) / 700.f, 0, 1); if (f < 1) feu(pi[m->victime].x, pi[m->victime].y + 1.2f, .3f, .3f + f * 1.6f, 0xFF8A1F, 1 - f); }
}

// ───────────── Textes de l'écran du haut ─────────────
void bandeau(const char *t, uint32_t c) { float l = largeur(15, t) + 26; arrondi(200 - l / 2, 7, l, 24, 12, ENCRE); arrondi(200 - l / 2 + 2, 9, l - 4, 20, 10, c); texte(200, 10.5f, 15, BLANC, 1, "%s", t); }
static void pastilles(void) {                // une pastille par joueur, avec son score
	const Mini *m = &P.m; int nb = 0, k = 0; for (int i = 0; i < P.n; i++) nb += P.participe[i]; if (!nb) return; float l = fminf(96, 392.f / nb), x = 200 - l * nb / 2; int h = partieHumain(&P);
	for (int i = 0; i < P.n; i++) if (P.participe[i]) {
		float a = x + l * k++; char b[24] = ""; int s = m->score[i];
		switch (m->id) { case MG_DEGAINE: if (m->tour && m->dGenre[i][m->tour - 1] == DEG_FAUX) snprintf(b, 24, "Trop tôt"); else if (m->tour && m->dGenre[i][m->tour - 1] == DEG_TEMPS) snprintf(b, 24, "%d ms", m->dMs[i][m->tour - 1]); else if (m->tour && m->dGenre[i][m->tour - 1] == DEG_RATE) snprintf(b, 24, "Raté"); else snprintf(b, 24, "..."); break;
			case MG_CHRONO: if (m->phase == CH_RESULTAT && m->joue[i]) { int e = m->essai[i]; char q[16]; secondes(q, 16, e < 0 ? -e : e); snprintf(b, 24, "%c%s", e < 0 ? '-' : '+', q); } else if (m->phase == CH_COURSE && m->joue[i]) snprintf(b, 24, m->appui[i] >= 0 ? "STOP" : "..."); else if (s) secondes(b, 24, s); break;
			case MG_TREMPLIN: if (m->phase == TR_RESULTAT && m->joue[i]) { if (m->essai[i]) snprintf(b, 24, "%d m", m->essai[i]); else snprintf(b, 24, "Chute !"); } else if (s) snprintf(b, 24, "%d m", s); break;
			case MG_ESCALIER: if (m->phase == ESC_REVELE) snprintf(b, 24, m->coince[i] ? "%d bloqué" : "+%d", m->choix[i]); else snprintf(b, 24, m->choix[i] ? "Prêt" : "%d/12", s); break;
			case MG_LABYRINTHE: if (m->arrive[i]) secondes(b, 24, m->arrive[i]); else snprintf(b, 24, "%d cases", s); break;
			case MG_COUPDOEIL: case MG_VAETVIENT: if (m->phase == CO_REPOND && m->joue[i]) snprintf(b, 24, m->choix[i] >= 0 ? "Prêt" : "..."); else if (m->phase == CO_REVELE && m->joue[i]) { if (m->choix[i] < 0) snprintf(b, 24, "Rien"); else snprintf(b, 24, "%d", m->choix[i]); } else snprintf(b, 24, "%d pt%s", s, s > 1 ? "s" : ""); break;
			case MG_LIANE: case MG_PHOTO: case MG_RESSORT: { const char *u = m->id == MG_RESSORT ? " cm" : ""; if (m->phase == TR_RESULTAT && m->joue[i]) { if (m->essai[i]) snprintf(b, 24, "%d%s", m->essai[i], u); else snprintf(b, 24, m->id == MG_LIANE ? "Plouf !" : "Raté"); } else if (m->phase == TR_COURSE && m->joue[i]) snprintf(b, 24, m->appui[i] >= 0 ? m->id == MG_PHOTO ? "Clic !" : "Hop !" : "..."); else if (s) snprintf(b, 24, "%d%s", s, u); break; }
			default: if (m->id > MG_CADEAUX) pastille2(i, b, 24); else snprintf(b, 24, "%d", s); }
		arrondi(a + 1, 213, l - 2, 25, 10, ENCRE); arrondi(a + 2.5f, 214.5f, l - 5, 22, 9, i == h ? SOLEIL : BLANC); tete(a + 13, 226, 7.5f, &P.j[i].av, false);
		float px = 14, w = largeur(px, b); if (w > l - 27) px *= (l - 27) / w; uint32_t c = ENCRE; if (m->t - m->flashA[i] < 700 && m->flashA[i]) c = m->flash[i] < 0 ? 0xC8281E : 0x16803F; if (P.etape != ET_JEU) snprintf(b, 24, "%s", ""); if (m->id == MG_ESCALIER && m->phase == ESC_REVELE) c = m->coince[i] ? 0xC8281E : 0x16803F; texte(a + 23 + (l - 26) / 2, 225.5f - px * .56f, px, c, 1, "%s", b); }
}
static void confettis(void) { static const uint32_t C[6] = {0xF0483E, 0xFFC83D, 0x2DB866, 0x2F7BEF, 0xF45FAE, 0x9257E8}; for (int i = 0; i < 46; i++) { float v = 38 + i * 13 % 37, y = fmodf(tSc * v + i * 53, 290) - 25; if (tSc * v < y - 20 - i * 3) continue; float x = i * 97 % 400 + sinf(temps * 2 + i) * 12, l = 3 + 3 * fabsf(sinf(temps * 5 + i)); rect(x, y, l, 6, C[i % 6], 255); } }
static void parDessus(void);
void scPar_dessus(void) { parDessus(); succesHaut(); }
static void parDessus(void) {
	const Mini *m = &P.m; char b[80];
	if (ecran == A_TITRE) { float o = sinf(temps * 2) * 2; titre(200, 12 + o, 62, SOLEIL, 1, "RzParty"); titre(200, 73 + o, 21, BLANC, 1, "Le jeu de fête, sur 3DS");  return; }
	if (ecran == A_MODES) { modesHaut(); return; } if (ecran == A_SOIREE) { soireeHaut(); return; } if (ecran == A_PLATEAU) { titre(200, 8, 32, BLANC, 1, "Réglages du Plateau"); return; }
	if (ecran == A_SALON || ecran == A_AJOUT || (ecran == A_MINIS && !distant())) { titre(200, 8, 32, BLANC, 1, "Le salon"); if (!P.n) texte(200, 50, 17, ENCRE, 1, "Ajoute au moins deux joueurs pour commencer"); return; }
	if (ecran == A_SANSFIL || (ecran == A_MINIS && P.reseau)) { titre(200, 8, 32, BLANC, 1, P.reseau ? "Le salon" : "Plusieurs 3DS"); if (P.reseau && P.n) { snprintf(b, sizeof b, P.reseau == HOTE ? "Tes amis choisissent « Plusieurs 3DS » pour te rejoindre" : "Tu es dans le salon !"); float l = largeur(14, b) + 22; arrondi(200 - l / 2, 50, l, 22, 11, ENCRE); texte(200, 53, 14, BLANC, 1, "%s", b); } return; }
	if (ecran == A_RECORDS) { titre(200, 8, 32, BLANC, 1, "Les records"); return; }
	if ((ecran == A_FICHE || ecran == A_SUCCES) && fiche >= 0 && fiche < P.n) { titre(200, 8, 30, BLANC, 1, "%s", P.j[fiche].nom); return; }
	if (ecran == A_LIGNE) {
		if (LG.etat == LG_SALON && P.enLigne) { titre(200, 6, 20, BLANC, 1, "Salon"); titre(200, 26, 54, SOLEIL, 1, "%s", LG.code); char q[140]; snprintf(q, sizeof q, "Tes amis tapent ce code sur %s", J.serveur); float l = largeur(14, q) + 22; arrondi(200 - l / 2, 86, l, 22, 11, ENCRE); texte(200, 89, 14, BLANC, 1, "%s", q); }
		else titre(200, 8, 32, BLANC, 1, "Jouer en ligne"); return; }
	if (ecran != A_PARTIE) return;
	if (P.enLigne && LG.etat == LG_REPRISE) { titre(200, 100, 24, 0xFFB3A8, 1, "Je reprends ta place..."); }
	if (P.reseau == INVITE && partageSilence(&G) > 2500) titre(200, 100, 24, 0xFFB3A8, 1, "On attend l'hôte...");
	if (P.enLigne && LG.autre) { titre(200, 8, 28, SOLEIL, 1, "%s", LG.nomMini[0] ? LG.nomMini : "Partie en cours"); return; }
	int h = partieHumain(&P);
	switch (P.etape) {
		case ET_TABLE: tableHaut(h); break;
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
				case MG_LABYRINTHE: snprintf(b, sizeof b, "Vers la case dorée !   %d", (int)((reste(m->fin, m->t) + 999) / 1000)); bandeau(b, COUL_MINI[m->id]); break;
				case MG_BANDITS: snprintf(b, sizeof b, "%d", (int)((reste(m->fin, m->t) + 999) / 1000)); bandeau(b, COUL_MINI[m->id]); break;
				case MG_COUPDOEIL: { static const char *Q[4] = {"étoiles", "ronds", "triangles", "carrés"}; if (m->phase == CO_MONTRE) bandeau("Regarde bien tout !", COUL_MINI[m->id]); else if (m->phase == CO_REPOND) { bandeau("Fais appel à ta mémoire", COUL_MINI[m->id]); titre(200, 34, 28, BLANC, 1, "Combien de %s ?", Q[m->demande & 3]); } else { snprintf(b, sizeof b, "Il y avait %d %s", m->reponse, Q[m->demande & 3]); bandeau(b, COUL_MINI[m->id]); } break; }
				case MG_VAETVIENT: if (m->phase == CO_MONTRE) { if (!m->mouv) { bandeau("Retiens bien...", COUL_MINI[m->id]); titre(200, 34, 26, SOLEIL, 1, "Déjà %d dans la maison", m->depart0); } else bandeau("Ils entrent à gauche, ils sortent à droite", COUL_MINI[m->id]); } else if (m->phase == CO_REPOND) bandeau("Combien sont dans la maison ?", COUL_MINI[m->id]); else { bandeau("Tout le monde dehors !", COUL_MINI[m->id]); titre(200, 34, 44, SOLEIL, 1, "%d", m->reponse); } break;
				case MG_LIANE: snprintf(b, sizeof b, "Essai %d sur 3   Lâche vers l'avant !", m->tour); bandeau(b, COUL_MINI[m->id]); break;
				case MG_RESSORT: snprintf(b, sizeof b, "Saut %d sur 3   Tout en haut du rebond !", m->tour); bandeau(b, COUL_MINI[m->id]); break;
				case MG_CADEAUX: snprintf(b, sizeof b, "Empile les cadeaux !   %d", (int)((reste(m->fin, m->t) + 999) / 1000)); bandeau(b, COUL_MINI[m->id]); break;
				case MG_PHOTO: if (h >= 0 && m->appui[h] >= 0 && m->phase != TR_PRET) { float f = (m->t - m->depart - m->appui[h]) / 350.f; if (f < 1) rect(0, 0, 400, 240, BLANC, 255 * (1 - borne(f, 0, 1))); if (m->phase == TR_RESULTAT) { rect(80, 34, 240, 8, BLANC, 255); rect(80, 34, 8, 172, BLANC, 255); rect(312, 34, 8, 172, BLANC, 255); rect(80, 190, 240, 20, BLANC, 255); } } snprintf(b, sizeof b, m->phase == TR_RESULTAT && h >= 0 ? "Ta photo" : "Photo %d sur 3   Guette LE sourire !", m->tour); bandeau(b, COUL_MINI[m->id]); break;
				default: haut2(h); break;
			}
			if (m->id == MG_TRESOR && m->phase != J_APRES) for (int k = 0; k < 5; k++) { snprintf(b, sizeof b, "%d", m->suite[k]); titre(200 + (k - 2) * 69, 150, 30, SOLEIL, 1, "%s", b); }
			if (m->id == MG_VISAGE && m->phase != J_AVANT) for (int k = 0; k < 12; k++) { float X = 200 + (k % 6 - 2.5f) * 53.5f, Y = k < 6 ? 110 : 185; arrondi(X - 13, Y, 26, 18, 6, m->phase == J_APRES && k == m->reponse ? SOLEIL : BLANC); texte(X, Y + 1, 14, ENCRE, 1, "%d", k + 1); }
			pastilles(); break;
		case ET_RESULTATS: titre(200, 8, 28, SOLEIL, 1, "%s", FICHES[m->id].nom); break;
		case ET_PODIUM: { if (P.perdu) { titre(200, 8, 34, 0xFF8A80, 1, "Chaviré !"); break; } confettis(); if (P.mode == MO_BATEAU) { titre(200, 8, 32, SOLEIL, 1, "Bravo, l'équipage !"); break; } int g = 0, qui = 0; for (int i = 0; i < P.n; i++) if (P.gagnant[i]) { g++; qui = i; } if (P.mode == MO_DEFIS) titre(200, 8, 32, SOLEIL, 1, "%d points !", P.tb.val2); else if (P.mode == MO_SOLO && P.j[qui].score < modeOption(&P)) titre(200, 8, 28, 0xFF8A80, 1, "Arrêté à l'étape %d", P.j[qui].score + 1); else if (g == 1) titre(200, 8, 32, SOLEIL, 1, "%s gagne !", P.j[qui].nom); else titre(200, 8, 32, SOLEIL, 1, "Égalité !"); break; }
	}
}
