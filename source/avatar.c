// Les avatars de RzParty, portés de packages/minigames/src/three/avatar3d.ts avec les mêmes cotes.
#include "rendu.h"
#include <math.h>

const uint32_t PALETTE[NB_COULEURS] = {0xF0483E, 0xFF8A1F, 0xF7C21B, 0x7BCB3A, 0x2DB866, 0x18BDBD, 0x4FB3F6, 0x2F7BEF, 0x9257E8, 0xF45FAE, 0x9A6542, 0xE9EEF4, 0x5A6478};
enum { ROND, GRAND, CARRE, POIRE };
static float hy, hr, cou, top; static bool carre;                       // tête : centre, rayon, cou, sommet
static float tb, tt, cy, dem, tr;                                        // corps : bas, haut, capsule
static const float PROFIL[7][2] = {{0, 0}, {.28f, .02f}, {.34f, .14f}, {.30f, .32f}, {.18f, .50f}, {.12f, .60f}, {0, .62f}};
static int forme;
static float surface(float x, float y) { return carre ? .24f : sqrtf(fmaxf(0, hr * hr - x * x - y * y)); }
static float rayon(float y) {
	if (forme == CARRE) return .24f;
	if (forme == POIRE) { for (int i = 1; i < 7; i++) if (y <= PROFIL[i][1]) return PROFIL[i - 1][0] + (PROFIL[i][0] - PROFIL[i - 1][0]) * (y - PROFIL[i - 1][1]) / fmaxf(1e-6f, PROFIL[i][1] - PROFIL[i - 1][1]); return 0; }
	float d = fmaxf(0, fabsf(y - cy) - dem); return sqrtf(fmaxf(0, tr * tr - d * d));
}
#define EN(x, y, z) for (int _u = (fSauve(), fPlace(x, y, z), 1); _u; _u = (fRend(), 0))
static void visage(float x, float y, float av) { fPlace(x, hy + y, surface(x, y) + av); }
#define SUR(x, y, av) for (int _u = (fSauve(), visage(x, y, av), 1); _u; _u = (fRend(), 0))
static void arc(float R, float r, float deb, float lon) { fSauve(); fTourneZ(deb); fTore(R, r, 4, 8, lon); fRend(); }
static void etoile(float R, float r, uint32_t c) {
	uint32_t q[4] = {c, c, c, c}; for (int i = 0; i < 10; i += 2) { float a = PI_F / 2 + i * PI_F / 5, d = PI_F / 5; fQuad((float[4][3]){{0, 0, 0}, {cosf(a - d) * r, sinf(a - d) * r, 0}, {cosf(a) * R, sinf(a) * R, 0}, {cosf(a + d) * r, sinf(a + d) * r, 0}}, q); }
}
static void corps(uint32_t c) {
	fBord(true); fCouleur(c); carre = forme == CARRE;
	switch (forme) {
		case GRAND: EN(0, .36f, 0) fCapsule(.19f, .3f, 14); hy = .86f; hr = .23f; cy = .36f; dem = .15f; tr = .19f; break;
		case CARRE: EN(0, .24f, 0) fBoiteRonde(.52f, .44f, .42f, .1f); EN(0, .74f, 0) fBoiteRonde(.56f, .5f, .48f, .14f); hy = .74f; hr = .27f; cou = .48f; top = .99f; tb = .02f; tt = .46f; fBord(false); return;
		case POIRE: fProfil(PROFIL, 7, 16); hy = .8f; hr = .22f; tb = 0; tt = .6f; break;
		default: EN(0, .32f, 0) fCapsule(.25f, .14f, 16); hy = .8f; hr = .28f; cy = .32f; dem = .07f; tr = .25f;
	}
	EN(0, hy, 0) fSphere(hr, 18, 12);
	cou = hy - hr * .9f; top = hy + hr; if (forme != POIRE) { tb = cy - dem - tr; tt = cy + dem + tr; } fBord(false);
}
static void figure(const Avatar *a, bool dort) {
	float s = hr / .27f, ex = .1f * s, ey = .01f * s; int k = dort ? 4 : a->yeux; fUni(true);
	for (int c = -1; c <= 1; c += 2) { float x = c * ex;
		if (k == 6) { SUR(x, ey, .012f) etoile(.068f * s, .032f * s, ENCRE); SUR(x, ey, .018f) etoile(.055f * s, .024f * s, 0xFFD23F); }
		else if (k == 1) { fCouleur(ENCRE); SUR(x, ey - .01f * s, .01f) arc(.035f * s, .011f * s, 0, PI_F); }
		else if (k == 4) { fCouleur(ENCRE); SUR(x, ey + .01f * s, .01f) arc(.035f * s, .011f * s, PI_F, PI_F); }
		else { bool g = k == 3; fCouleur(0xFFFFFF); SUR(x, ey, .005f) { fEchelle(1, g ? 1 : 1.3f, .45f); fSphere(g ? .05f * s : .042f * s, 10, 7); }
			fCouleur(ENCRE); SUR(x + (k == 2 ? .012f : .006f) * s, ey - .01f * s, (g ? .03f : .022f) * s) { fEchelle(1, 1, .5f); fSphere((g ? .018f : .024f) * s, 8, 6); }
			if (k == 5) for (int q = -1; q <= 1; q++) SUR(x + q * .022f * s, ey + .07f * s, .012f) { fTourneZ(-(q + c * .6f) * .45f); fBoite(.010f * s, .035f * s, .008f); }
			if (k == 2) SUR(x, ey + .06f * s, .01f) { fTourneZ(c * -.25f); fBoite(.08f * s, .018f * s, .01f); } } }
	fCouleur(0xFF9BB0); for (int c = -1; c <= 1; c += 2) SUR(c * .16f * s, -.08f * s, .005f) { fEchelle(1.3f, .7f, .25f); fSphere(.035f * s, 8, 6); }
	float my = -.11f * s; if (a->extra == 3) { fUni(false); return; }
	fCouleur(ENCRE);
	switch (a->bouche) {
		case 1: SUR(0, my + .015f * s, .005f) { fEchelle(1.2f, 1, .4f); fSphereP(.05f * s, 10, 4, PI_F / 2, PI_F / 2); fCylindre(.05f * s, .05f * s, .002f, 10, true); } break;
		case 2: SUR(0, my, .005f) { fEchelle(.9f, 1.15f, .4f); fSphere(.025f * s, 8, 6); } break;
		case 4: SUR(0, my, .008f) fBoite(.08f * s, .016f * s, .01f); break;
		case 5: SUR(0, my + .03f * s, .01f) arc(.05f * s, .011f * s, PI_F, PI_F); fCouleur(0xFFFFFF); for (int c = -1; c <= 1; c += 2) SUR(c * .012f * s, my - .028f * s, .012f) fBoite(.022f * s, .03f * s, .012f); break;
		case 6: fCouleur(0xFF6B8B); for (int c = -1; c <= 1; c += 2) SUR(.005f * s, my + c * .012f * s, .01f) { fEchelle(1.1f, .8f, .5f); fSphere(.018f * s, 8, 6); } break;
		case 3: SUR(0, my + .03f * s, .01f) arc(.05f * s, .011f * s, PI_F, PI_F); fCouleur(0xFF7A8A); SUR(.015f * s, my - .01f * s, .012f) { fEchelle(1, 1.2f, .5f); fSphere(.022f * s, 8, 6); } break;
		default: SUR(0, my + .03f * s, .01f) arc(.05f * s, .011f * s, PI_F, PI_F);
	}
	fUni(false);
}
static void chapeau(int h, uint32_t c) {
	float r = hr; fCouleur(c); fBord(true);
	switch (h) {
		case 1: if (carre) { EN(0, top + .03f, 0) fBoiteRonde(.6f, .14f, .52f, .06f); EN(0, top - .02f, .32f) fBoiteRonde(.42f, .03f, .24f, .012f); break; }
			EN(0, hy + r * .15f, 0) fSphereP(r * 1.03f, 18, 7, 0, PI_F / 2.1f); EN(0, hy + r * .2f, r * .6f) fCylindreP(r * .75f, r * .75f, .03f, 12, true, -PI_F / 2, PI_F); break;
		case 2: fBord(false); fDouble(true); EN(0, top - r * .02f, 0) fCylindre(r * .6f, r * .62f, r * .32f, 16, false); fDouble(false);
			for (int i = 0; i < 5; i++) { float a = i * PI_F * .4f; fCouleur(c); EN(sinf(a) * r * .6f, top + r * .28f, cosf(a) * r * .6f) fCone(r * .12f, r * .3f, 6); fCouleur(0xFFFFFF); EN(sinf(a) * r * .62f, top + r * .42f, cosf(a) * r * .62f) fSphere(r * .06f, 6, 4); } break;
		case 3: fSauve(); fTourneZ(-.15f); EN(0, top + r * .45f, 0) fCone(r * .75f, r * 1.5f, 16); fCouleur(0xFFFFFF); EN(0, top + r * 1.2f, 0) fSphere(r * .16f, 8, 6); fRend(); break;
		case 4: if (carre) { EN(0, top + .04f, 0) fBoiteRonde(.62f, .2f, .54f, .08f); fCouleur(0xFFFFFF); EN(0, top + .2f, 0) fSphere(r * .2f, 10, 7); break; }
			EN(0, hy + r * .2f, 0) fSphereP(r * 1.04f, 18, 7, 0, PI_F / 2); fBord(false); fCouleur(melange(0, c, .85f)); EN(0, hy + r * .22f, 0) { fTourneX(PI_F / 2); fTore(r, r * .12f, 6, 18, 2 * PI_F); }
			fBord(true); fCouleur(0xFFFFFF); EN(0, top + r * .25f, 0) fSphere(r * .2f, 10, 7); break;
		case 5: EN(r * .55f, top - r * .15f, r * .35f) { fTourneY(.6f); fTourneZ(-.4f); for (int k = -1; k <= 1; k += 2) { fSauve(); fPlace(k * r * .2f, 0, 0); fTourneZ(k * PI_F / 2); fCone(r * .22f, r * .4f, 10); fRend(); } fSphere(r * .1f, 8, 6); } break;
		case 6: fBord(false); fCouleur(0x4F8A2B); EN(0, top + r * .18f, 0) fCylindre(.010f, .012f, r * .4f, 6, false); fBord(true); fCouleur(c); EN(r * .22f, top + r * .42f, 0) { fTourneZ(.5f); fEchelle(1.4f, .35f, .8f); fSphere(r * .25f, 10, 7); } break;
		case 7: { float t = carre ? top : top - r * .12f; fSauve(); fTourneZ(-.08f); EN(0, t, 0) fCylindre(r * .95f, r * .95f, .025f, 18, true); EN(0, t + r * .48f, 0) fCylindre(r * .6f, r * .62f, r * .95f, 18, true);
			fBord(false); fCouleur(melange(0, c, .55f)); EN(0, t + r * .14f, 0) fCylindre(r * .625f, r * .635f, r * .2f, 18, false); fRend(); break; }
		case 10: { chapeau(1, c); float y = carre ? top + .1f : hy + r * 1.18f; fCouleur(ENCRE); EN(0, y + r * .15f, 0) fCylindre(.012f, .012f, r * .35f, 6, false); EN(0, y + r * .36f, 0) fSphere(r * .08f, 8, 6);
			fBord(true); for (int k = -1; k <= 1; k += 2) { fCouleur(k < 0 ? 0xFFC83D : 0xF0483E); EN(k * r * .3f, y + r * .34f, 0) { fTourneX(k * .3f); fEchelle(1, .14f, .4f); fSphere(r * .3f, 10, 6); } } break; }
		case 11: { float y = carre ? top - .02f : top - r * .2f; EN(0, y + r * .18f, 0) fCylindre(r * .68f, r * .66f, r * .36f, 16, false); fCouleur(0xFFFFFF); EN(0, y + r * .72f, 0) fSphere(r * .55f, 12, 8); for (int i = 0; i < 5; i++) { float a = i * PI_F * .4f + .3f; EN(sinf(a) * r * .5f, y + r * .66f, cosf(a) * r * .5f) fSphere(r * .34f, 10, 7); } break; }
		case 12: { float y = carre ? top : top - r * .14f; EN(0, y, 0) fCylindre(r * 1.2f, r * 1.2f, .03f, 18, true); EN(0, y + r * .38f, 0) fCylindre(r * .36f, r * .68f, r * .75f, 16, true); EN(r * .18f, y + r * 1.05f, 0) { fTourneZ(-.5f); fCone(r * .36f, r * .85f, 14); } fBord(false); fCouleur(0xFFC83D); EN(0, y + r * .12f, 0) fCylindre(r * .64f, r * .7f, r * .17f, 16, false); break; }
		case 13: { fBord(false); float an = r * (carre ? 1.08f : .86f), y = carre ? top - .03f : hy + r * .62f; for (int i = 0; i < 8; i++) { float a = i * PI_F / 4; EN(sinf(a) * an, y, cosf(a) * an) { fTourneY(a); fCouleur(i % 4 == 0 ? 0xFFFFFF : i % 2 ? 0xF45FAE : c); for (int k = 0; k < 5; k++) { float p = k * PI_F * .4f; fSauve(); fPlace(cosf(p) * r * .14f, sinf(p) * r * .14f, 0); fEchelle(1, 1, .5f); fSphere(r * .13f, 6, 4); fRend(); } fCouleur(0xFFC83D); fPlace(0, 0, r * .05f); fSphere(r * .1f, 6, 4); } } break; }
		case 14: { float k = carre ? .72f : .86f, y = carre ? top - .04f : hy + r * .42f; EN(0, y, 0) { fEchelle(1, k, 1); fSphereP(r * 1.3f, 18, 8, 0, PI_F / 2); } fBord(false); fCouleur(0xFFF1DC); EN(0, y - r * .04f, 0) fCylindre(r * 1.28f, r * 1.1f, r * .1f, 18, true); fCouleur(0xFFFFFF);
			static const float S_[6][3] = {{.35f, .55f, .24f}, {-.6f, .85f, .2f}, {1.7f, .6f, .24f}, {3, .75f, .26f}, {-1.8f, .5f, .2f}, {.2f, 1.25f, .2f}}; for (int i = 0; i < 6; i++) { float a = S_[i][0], u = S_[i][1], d = r * 1.29f; EN(sinf(a) * cosf(u) * d, y + sinf(u) * d * k, cosf(a) * cosf(u) * d) { fTourneY(a); fTourneX(-u); fEchelle(1, 1, .25f); fSphere(r * S_[i][2], 8, 6); } } break; }
		case 15: fUni(true); fCouleur(0xFFD95A); EN(0, top + r * .42f, 0) { fTourneX(PI_F / 2 - .18f); fTore(r * .62f, r * .09f, 6, 20, 2 * PI_F); } fUni(false); break;
		case 8: case 9: { bool chat = h == 8; for (int k = -1; k <= 1; k += 2) { float x = k * r * (chat ? .6f : .48f), y = carre ? top + r * .12f : hy + sqrtf(fmaxf(0, r * r - x * x)) * .92f + r * .12f;
			EN(x, y, 0) { fTourneZ(-k * (chat ? .35f : .55f)); fCouleur(c); fBord(true); fSauve(); if (chat) fTourneY(PI_F / 4); fCone(r * (chat ? .3f : .14f), r * (chat ? .55f : .42f), chat ? 4 : 8); fRend();
				if (chat) { fBord(false); fCouleur(0xFF9BB0); fPlace(0, -r * .04f, r * .12f); fEchelle(1, 1, .5f); fTourneY(PI_F / 4); fCone(r * .16f, r * .36f, 4); } } } break; }
	}
	fBord(false);
}
static void accessoire(int e, uint32_t c, uint32_t cb) {
	float s = hr / .27f; fCouleur(c);
	switch (e) {
		case 1: fUni(true); fCouleur(ENCRE); for (int k = -1; k <= 1; k += 2) EN(k * .1f * s, hy + .01f * s, surface(k * .1f * s, .01f * s) + .03f * s) fTore(.06f * s, .011f * s, 4, 14, 2 * PI_F); EN(0, hy + .02f * s, surface(0, 0) + .035f * s) fBoite(.08f * s, .014f * s, .01f); fUni(false); break;
		case 2: fBord(true); EN(0, cou + .02f, 0) { fTourneX(PI_F / 2); fTore(.22f * s, .05f * s, 6, 18, 2 * PI_F); } EN(.1f * s, cou - .1f * s, .2f * s) { fTourneZ(.2f); fBoite(.07f * s, .2f * s, .04f * s); } fBord(false); break;
		case 3: fCouleur(melange(0, cb, .45f)); for (int k = -1; k <= 1; k += 2) EN(k * .05f * s, hy - .085f * s, surface(k * .05f * s, -.085f * s) + .01f) { fTourneZ(k * .25f); fEchelle(1.5f, .6f, .5f); fSphere(.045f * s, 10, 7); } break;
		case 4: for (int k = -1; k <= 1; k += 2) EN(k * .045f * s, cou, carre ? .23f : .2f * s + .04f) { fTourneZ(k * PI_F / 2); fCone(.05f * s, .09f * s, 8); } fCouleur(melange(0, c, .7f)); EN(0, cou, (carre ? .23f : .2f * s + .04f) + .01f) fSphere(.022f * s, 8, 6); break;
		case 6: { float y = cou - .16f * s, z = carre ? .22f : rayon(y); for (int k = -1; k <= 1; k += 2) EN(k * .045f * s, y + .08f * s, z + .012f) { fTourneZ(k * .42f); fBoite(.035f * s, .2f * s, .012f); }
			fBord(true); fCouleur(0xFFC83D); EN(0, y - .02f * s, z + .025f) { fTourneX(PI_F / 2); fCylindre(.065f * s, .065f * s, .022f, 14, true); } fBord(false); fUni(true); EN(0, y - .02f * s, z + .039f) etoile(.042f * s, .018f * s, 0xFFFFFF); fUni(false); break; }
		case 7: { static const float A_[3][3] = {{.34f, .75f, .1f}, {.28f, .3f, .02f}, {.2f, -.15f, -.05f}}; float y = tb + (tt - tb) * .62f, d = carre ? .21f : rayon(y); fCouleur(0xFFFFFF); fBord(true);
			for (int k = -1; k <= 1; k += 2) EN(k * .1f, y, -d - .01f) { fTourneY(k * .2f); for (int i = 0; i < 3; i++) { float l = A_[i][0] * 1.45f, t = A_[i][1]; fSauve(); fPlace(k * cosf(t) * l * .45f, A_[i][2] * 1.45f + sinf(t) * l * .45f, 0); fTourneZ(k * t); fEchelle(l, .19f, .05f); fSphere(.5f, 10, 7); fRend(); } } fBord(false); break; }
		case 5: { float h = fmaxf(.3f, cou - .03f), l = 0; for (int k = 0; k <= 10; k++) l = fmaxf(l, rayon(tb + (tt - tb) * k / 10)); if (carre) l = hypotf(.52f, .42f) / 2; float ep = carre ? l * .85f : fmaxf(.12f, rayon(cou - .04f)) + .05f;
			fDouble(true); EN(0, .03f + h / 2, -.02f) fCylindreP(ep, l + .07f, h, 14, false, PI_F / 2 + .25f, PI_F - .5f); fDouble(false); break; }
	}
}
static void motif(int m, uint32_t c, uint32_t cb) {
	float h = tt - tb;
	if (m == 1) { float y = tb + h * .42f, r = carre ? .17f : rayon(y) * .68f, d = 0; for (int k = -3; k <= 3; k++) d = fmaxf(d, rayon(y + k / 3.f * h * .3f)); fCouleur(melange(cb, 0xFFFFFF, .5f)); EN(0, y, (carre ? .21f : d) - .02f) { fEchelle(r, h * .3f, .05f); fSphere(1, 14, 9); } }
	fCouleur(c);
	if (m == 3) for (int k = 0; k < 3; k++) { float y = tb + h * (.28f + .22f * k); EN(0, y, 0) { if (carre) fBoite(.532f, .05f, .432f); else { fTourneX(PI_F / 2); fTore(rayon(y) - .004f, .024f, 5, 18, 2 * PI_F); } } }
	static const float P[7][3] = {{-.5f, .35f, .055f}, {.6f, .55f, .045f}, {.1f, .7f, .04f}, {-.15f, .2f, .04f}, {1.6f, .4f, .05f}, {-1.7f, .55f, .045f}, {2.8f, .45f, .05f}};
	if (m == 2) for (int k = 0; k < 7; k++) { float a = P[k][0], y = tb + h * P[k][1], r = rayon(y); bool av = fabsf(a) < 1; fSauve();
		if (carre) { fPlace(av ? a * .3f : (a > 0 ? .26f : -.26f), y, av ? .21f : 0); if (!av) fTourneY(PI_F / 2); } else { fPlace(sinf(a) * r, y, cosf(a) * r); fTourneY(a); }
		fEchelle(1, 1, .35f); fSphere(P[k][2], 8, 6); fRend(); }
}
Maille avatarMaille(const Avatar *a, bool bot, bool dort) {
	uint32_t c = teinte(a->corps), ac = teinte(a->accent); forme = a->forme;
	fDebut(); corps(c); if (a->motif) motif(a->motif, ac, c); figure(a, dort); if (a->chapeau) chapeau(a->chapeau, ac); if (a->extra) accessoire(a->extra, ac, c);
	if (bot) { fCouleur(ENCRE); EN(-.1f, top + .06f, 0) { fTourneZ(.35f); fCylindre(.012f, .012f, .16f, 6, false); } fBord(true); fCouleur(0xFFC83D); EN(-.13f, top + .14f, 0) fSphere(.038f, 8, 6); fBord(false); }
	return fFin();
}
