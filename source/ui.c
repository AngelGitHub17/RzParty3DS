#include "appli.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

Entree E; static C2D_Font fTexte, fTitre; static C2D_SpriteSheet planche; static C2D_TextBuf tb;
static struct { float x, y, l, h; } zones[64], avant[64]; static int nz, nAvant, enfoncee = -1, foc = -1; static bool voirFoc; static u32 consomme; static int sansFoc;
bool uiFocus(void) { return voirFoc && foc >= 0; }

void uiInit(void) { fTexte = C2D_FontLoad("romfs:/texte.bcfnt"); fTitre = C2D_FontLoad("romfs:/titre.bcfnt"); planche = C2D_SpriteSheetLoad("romfs:/icones.t3x"); C2D_FontSetFilter(fTexte, GPU_LINEAR, GPU_LINEAR); C2D_FontSetFilter(fTitre, GPU_LINEAR, GPU_LINEAR); tb = C2D_TextBufNew(8192); }
void uiDebut(void) {
	C2D_TextBufClear(tb); consomme = 0; sansFoc = 0;
	touchPosition t; hidTouchRead(&t); bool av = E.doigt; E.bas = hidKeysDown(); E.tenu = hidKeysHeld(); E.doigt = E.tenu & KEY_TOUCH; E.pose = E.doigt && !av; E.leve = !E.doigt && av;
	if (E.doigt) { E.x = t.px; E.y = t.py; voirFoc = false; }
	memcpy(avant, zones, sizeof zones); nAvant = nz; nz = 0;
	int dx = !!(E.bas & KEY_DRIGHT) - !!(E.bas & KEY_DLEFT), dy = !!(E.bas & KEY_DDOWN) - !!(E.bas & KEY_DUP);
	if ((dx || dy) && nAvant) {
		if (!voirFoc || foc < 0 || foc >= nAvant) { voirFoc = true; if (foc < 0 || foc >= nAvant) foc = 0; }
		else { float cx = avant[foc].x + avant[foc].l / 2, cy = avant[foc].y + avant[foc].h / 2, best = 1e9f; int b = foc;
			for (int i = 0; i < nAvant; i++) if (i != foc) { float ex = avant[i].x + avant[i].l / 2 - cx, ey = avant[i].y + avant[i].h / 2 - cy, a = ex * dx + ey * dy, c = fabsf(dx ? ey : ex); if (a < 4) continue; float d = a + c * 2.2f; if (d < best) { best = d; b = i; } }
			foc = b; }
	}
	if (!E.doigt && !E.leve) enfoncee = -1;
}
void uiFin(void) { if (foc >= nz) foc = nz ? nz - 1 : -1; if (nz != nAvant) { if (!voirFoc) foc = -1; else foc = nz ? 0 : -1; } }

static void ecris(C2D_Font f, float x, float y, float px, u32 c, int al, float larg, const char *s) {
	C2D_Text t; C2D_TextFontParse(&t, f, tb, s); C2D_TextOptimize(&t); float e = px / 30; int o = C2D_WithColor | (al == 1 ? C2D_AlignCenter : al == 2 ? C2D_AlignRight : 0);
	if (larg > 0) C2D_DrawText(&t, o | C2D_WordWrap, x, y, .5f, e, e, c, larg); else C2D_DrawText(&t, o, x, y, .5f, e, e, c);
}
void texte(float x, float y, float px, uint32_t c, int al, const char *f, ...) { char b[300]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); ecris(fTexte, x, y, px, c2(c, 255), al, 0, b); }
void texteL(float x, float y, float px, uint32_t c, float l, const char *s) { ecris(fTexte, x, y, px, c2(c, 255), 0, l, s); }
void titre(float x, float y, float px, uint32_t c, int al, const char *f, ...) {
	char b[120]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
	if (c != ENCRE) { float d = px > 40 ? 3 : px > 24 ? 2 : 1.3f; for (int i = 0; i < 8; i++) ecris(fTitre, x + cosf(i * PI_F / 4) * d, y + sinf(i * PI_F / 4) * d, px, c2(ENCRE, 255), al, 0, b); ecris(fTitre, x, y + d * 1.6f, px, c2(ENCRE, 255), al, 0, b); }
	ecris(fTitre, x, y, px, c2(c, 255), al, 0, b);
}
float largeur(float px, const char *s) { C2D_Text t; float l, h; C2D_TextFontParse(&t, fTexte, tb, s); C2D_TextGetDimensions(&t, px / 30, px / 30, &l, &h); return l; }

void rect(float x, float y, float l, float h, uint32_t c, int a) { C2D_DrawRectSolid(x, y, .5f, l, h, c2(c, a)); }
void arrondi(float x, float y, float l, float h, float r, uint32_t c) {
	u32 k = c2(c, 255); r = fminf(r, fminf(l, h) / 2); C2D_DrawRectSolid(x + r, y, .5f, l - 2 * r, h, k); C2D_DrawRectSolid(x, y + r, .5f, l, h - 2 * r, k);
	for (int i = 0; i < 4; i++) { static const float C[9] = {1, .9808f, .9239f, .8315f, .7071f, .5556f, .3827f, .1951f, 0}; int pas = r > 13 ? 1 : r > 6 ? 2 : 4; float cx = i & 1 ? x + l - r : x + r, cy = i & 2 ? y + h - r : y + r, sx = i & 1 ? r : -r, sy = i & 2 ? r : -r; for (int q = 0; q < 8; q += pas) C2D_DrawTriangle(cx, cy, k, cx + sx * C[q], cy + sy * C[8 - q], k, cx + sx * C[q + pas], cy + sy * C[8 - q - pas], k, .5f); }
}
// Ronds en triangles : même réglage que les rectangles, donc pas de changement d'état entre les deux (important sur Old 3DS).
void ovale(float x, float y, float z, float l, float h, u32 k) {
	static float co[17], si[17]; if (!co[0]) for (int i = 0; i <= 16; i++) { co[i] = cosf(i * PI_F / 8); si[i] = sinf(i * PI_F / 8); }
	float a = l / 2, b = h / 2, cx = x + a, cy = y + b; int pas = a + b < 9 ? 2 : 1; for (int i = 0; i < 16; i += pas) C2D_DrawTriangle(cx, cy, k, cx + co[i] * a, cy + si[i] * b, k, cx + co[i + pas] * a, cy + si[i + pas] * b, k, z);
}
void disque2(float x, float y, float z, float r, u32 k) { ovale(x - r, y - r, z, 2 * r, 2 * r, k); }
void carte(float x, float y, float l, float h, uint32_t c) { arrondi(x, y + 3, l, h, 9, melange(c, 0x7FA6CC, .45f)); arrondi(x, y, l, h, 9, c); }
// Portrait complet pour les cartes et les grilles : la silhouette et le chapeau comptent, on doit reconnaître quelqu'un d'un coup d'œil
void portrait(float x, float y, float r, const Avatar *a) {
	uint32_t c = teinte(a->corps), ac = teinte(a->accent); u32 E1 = c2(ENCRE, 255), K = c2(ac, 255), B = c2(BLANC, 255); float hy = y - r;
	if (a->extra == 7) for (int k = -1; k <= 1; k += 2) for (int p = 0; p < 2; p++) { float e = p ? 0 : 1.2f; u32 q = p ? B : E1; ovale(x + k * r * 1.2f - r * .42f - e, y - r * .5f - e, .5f, r * .84f + 2 * e, r * .72f + 2 * e, q); ovale(x + k * r * 1.08f - r * .32f - e, y + r * .1f - e, .5f, r * .64f + 2 * e, r * .5f + 2 * e, q); }      // les ailes passent derrière
	for (int p = 0; p < 2; p++) { float e = p ? 0 : 1.6f; uint32_t q = p ? c : ENCRE; u32 k = c2(q, 255); switch (a->forme) { case 1: ovale(x - r * .72f - e, y - r * 1.25f - e, .5f, r * 1.44f + 2 * e, r * 2.3f + 2 * e, k); break; case 2: arrondi(x - r * .9f - e, y - r * .9f - e, r * 1.8f + 2 * e, r * 1.85f + 2 * e, r * .3f + e, q); break; case 3: disque2(x, y - r * .5f, .5f, r * .62f + e, k); ovale(x - r - e, y - r * .35f - e, .5f, r * 2 + 2 * e, r * 1.4f + 2 * e, k); break; default: disque2(x, y, .5f, r + e, k); } }
	if (a->forme == 1) hy = y - r * 1.2f; if (a->forme == 2) hy = y - r * .88f; if (a->forme == 3) hy = y - r * 1.08f; float w = r * (a->forme == 3 || a->forme == 1 ? .55f : .72f), ey = a->forme == 3 ? y - r * .5f : y - r * .12f;
	switch (a->chapeau) {
		case 1: ovale(x - w, hy - r * .25f, .5f, w * 2, r * .75f, E1); ovale(x - w + 1.2f, hy - r * .25f + 1.2f, .5f, w * 2 - 2.4f, r * .75f - 2.4f, K); arrondi(x, hy + r * .12f, w * 1.5f, r * .2f, 1.5f, ENCRE); break;
		case 2: for (int i = -1; i <= 1; i++) C2D_DrawTriangle(x + i * w * .62f - w * .4f, hy + r * .22f, c2(0xF2B705, 255), x + i * w * .62f + w * .4f, hy + r * .22f, c2(0xF2B705, 255), x + i * w * .72f, hy - r * .5f, c2(SOLEIL, 255), .5f); break;
		case 3: C2D_DrawTriangle(x - w * .85f, hy + r * .25f, E1, x + w * .85f, hy + r * .25f, E1, x, hy - r * .95f, E1, .5f); C2D_DrawTriangle(x - w * .65f, hy + r * .15f, K, x + w * .65f, hy + r * .15f, K, x, hy - r * .72f, K, .5f); break;
		case 4: ovale(x - w, hy - r * .35f, .5f, w * 2, r * .9f, E1); ovale(x - w + 1.2f, hy - r * .35f + 1.2f, .5f, w * 2 - 2.4f, r * .9f - 2.4f, K); disque2(x, hy - r * .36f, .5f, r * .2f, B); arrondi(x - w, hy + r * .1f, w * 2, r * .24f, 2, BLANC); break;
		case 5: for (int k = -1; k <= 1; k += 2) C2D_DrawTriangle(x, hy + r * .05f, K, x + k * w * .8f, hy - r * .3f, K, x + k * w * .8f, hy + r * .35f, K, .5f); disque2(x, hy + r * .05f, .5f, r * .16f, E1); break;
		case 6: trait(x, hy + r * .1f, x, hy - r * .35f, 2, 0x2D7A3A); ovale(x, hy - r * .62f, .5f, r * .62f, r * .32f, c2(0x5DB52E, 255)); break;
		case 7: arrondi(x - w * .62f, hy - r * .75f, w * 1.24f, r * .95f, 2, ENCRE); arrondi(x - w * 1.05f, hy + r * .08f, w * 2.1f, r * .2f, 1.5f, ENCRE); rect(x - w * .6f, hy - r * .12f, w * 1.2f, r * .16f, ac, 255); break;
		case 8: for (int k = -1; k <= 1; k += 2) { C2D_DrawTriangle(x + k * w * 1.05f, hy - r * .4f, E1, x + k * w * .2f, hy + r * .12f, E1, x + k * w * 1.1f, hy + r * .5f, E1, .5f); C2D_DrawTriangle(x + k * w * .96f, hy - r * .2f, K, x + k * w * .42f, hy + r * .12f, K, x + k * w * 1, hy + r * .32f, K, .5f); } break;
		case 10: ovale(x - w, hy - r * .25f, .5f, w * 2, r * .75f, E1); ovale(x - w + 1.2f, hy - r * .25f + 1.2f, .5f, w * 2 - 2.4f, r * .75f - 2.4f, K); arrondi(x, hy + r * .12f, w * 1.5f, r * .2f, 1.5f, ENCRE); trait(x, hy - r * .2f, x, hy - r * .6f, 1.8f, ENCRE); ovale(x - w * .85f, hy - r * .76f, .5f, w * .85f, r * .28f, c2(SOLEIL, 255)); ovale(x, hy - r * .76f, .5f, w * .85f, r * .28f, c2(0xF0483E, 255)); break;
		case 11: for (int p = 0; p < 2; p++) { float e = p ? 0 : 1.2f; u32 q = p ? B : E1; disque2(x - w * .5f, hy - r * .42f, .5f, r * .33f + e, q); disque2(x + w * .5f, hy - r * .42f, .5f, r * .33f + e, q); disque2(x, hy - r * .6f, .5f, r * .4f + e, q); } arrondi(x - w * .72f, hy - r * .2f, w * 1.44f, r * .4f, 2, ENCRE); rect(x - w * .72f + 1.2f, hy - r * .2f + 1.2f, w * 1.44f - 2.4f, r * .4f - 2.4f, ac, 255); break;
		case 12: C2D_DrawTriangle(x - w * .75f, hy + r * .1f, E1, x + w * .75f, hy + r * .1f, E1, x + w * .3f, hy - r * 1.15f, E1, .5f); C2D_DrawTriangle(x - w * .55f, hy + r * .1f, K, x + w * .6f, hy + r * .1f, K, x + w * .26f, hy - r * .92f, K, .5f); rect(x - w * .52f, hy - r * .1f, w * 1.1f, r * .16f, SOLEIL, 255); ovale(x - w * 1.45f, hy, .5f, w * 2.9f, r * .32f, E1); ovale(x - w * 1.45f + 1.2f, hy + 1.2f, .5f, w * 2.9f - 2.4f, r * .32f - 2.4f, K); break;
		case 13: for (int k = -2; k <= 2; k++) { float X = x + k * w * .5f, Y = hy + r * (.02f + k * k * .07f); disque2(X, Y, .5f, r * .25f, c2(k % 2 ? ac : k ? 0xF45FAE : BLANC, 255)); disque2(X, Y, .5f, r * .1f, c2(SOLEIL, 255)); } break;
		case 14: ovale(x - w * 1.5f, hy - r * .62f, .5f, w * 3, r * 1.1f, E1); ovale(x - w * 1.5f + 1.2f, hy - r * .62f + 1.2f, .5f, w * 3 - 2.4f, r * 1.1f - 2.4f, K); disque2(x - w * .7f, hy - r * .12f, .5f, r * .17f, B); disque2(x + w * .15f, hy - r * .34f, .5f, r * .19f, B); disque2(x + w * .95f, hy - r * .02f, .5f, r * .14f, B); break;
		case 15: ovale(x - w * .95f, hy - r * .62f, .5f, w * 1.9f, r * .5f, c2(0xC98F00, 255)); ovale(x - w * .95f + 1, hy - r * .62f + 1, .5f, w * 1.9f - 2, r * .5f - 2, c2(0xFFD95A, 255)); ovale(x - w * .6f, hy - r * .48f, .5f, w * 1.2f, r * .2f, c2(CIEL, 255)); break;
		case 9: for (int k = -1; k <= 1; k += 2) C2D_DrawTriangle(x + k * w * .85f, hy - r * .55f, B, x + k * w * .3f, hy + r * .1f, B, x + k * w * .9f, hy + r * .35f, B, .5f); break; }
	for (int k = -1; k <= 1; k += 2) { float X = x + k * r * .32f; switch (a->yeux) { case 1: trait(X - r * .16f, ey + r * .05f, X, ey - r * .12f, 1.8f, ENCRE); trait(X, ey - r * .12f, X + r * .16f, ey + r * .05f, 1.8f, ENCRE); break; case 4: trait(X - r * .17f, ey, X + r * .17f, ey, 1.8f, ENCRE); break; case 6: disque2(X, ey, .5f, r * .22f, c2(SOLEIL, 255)); disque2(X, ey, .5f, r * .09f, B); break;
			default: { float t = a->yeux == 3 ? .27f : .21f; disque2(X, ey, .5f, r * t, B); disque2(X + r * .03f, ey + r * .02f, .5f, r * (a->yeux == 3 ? .09f : .12f), E1); if (a->yeux == 2) trait(X - k * r * .2f, ey - r * .08f, X + k * r * .22f, ey - r * .28f, 2, ENCRE); if (a->yeux == 5) trait(X + k * r * .18f, ey - r * .16f, X + k * r * .34f, ey - r * .3f, 1.6f, ENCRE); } } }
	float by = ey + r * .48f; switch (a->bouche) { case 1: case 5: ovale(x - r * .24f, by - r * .1f, .5f, r * .48f, r * .32f, E1); if (a->bouche == 5) rect(x - r * .16f, by - r * .06f, r * .32f, r * .11f, BLANC, 255); break; case 2: case 6: disque2(x, by, .5f, r * .11f, a->bouche == 6 ? c2(0xC8281E, 255) : E1); break; case 3: rect(x - r * .2f, by - 1, r * .4f, 1.6f, ENCRE, 255); ovale(x - r * .1f, by, .5f, r * .22f, r * .24f, c2(0xF45F6A, 255)); break; case 4: rect(x - r * .18f, by - .8f, r * .36f, 1.6f, ENCRE, 255); break; default: trait(x - r * .22f, by - r * .06f, x, by + r * .08f, 1.7f, ENCRE); trait(x, by + r * .08f, x + r * .22f, by - r * .06f, 1.7f, ENCRE); }
	if (a->extra == 1) { for (int k = -1; k <= 1; k += 2) { float X = x + k * r * .32f; trait(X - r * .28f, ey - r * .26f, X + r * .28f, ey - r * .26f, 1.6f, ENCRE); trait(X - r * .28f, ey + r * .24f, X + r * .28f, ey + r * .24f, 1.6f, ENCRE); trait(X - r * .28f, ey - r * .26f, X - r * .28f, ey + r * .24f, 1.6f, ENCRE); trait(X + r * .28f, ey - r * .26f, X + r * .28f, ey + r * .24f, 1.6f, ENCRE); } }
	else if (a->extra == 3) { for (int k = -1; k <= 1; k += 2) ovale(k > 0 ? x : x - r * .36f, by - r * .22f, .5f, r * .36f, r * .18f, c2(0x5C3A22, 255)); } else if (a->extra == 2) arrondi(x - r * .6f, y + r * .74f, r * 1.2f, r * .26f, 2, ac); else if (a->extra == 4) for (int k = -1; k <= 1; k += 2) C2D_DrawTriangle(x, y + r * .8f, K, x + k * r * .38f, y + r * .6f, K, x + k * r * .38f, y + r, K, .5f); else if (a->extra == 6) { trait(x - r * .3f, y + r * .5f, x, y + r * .8f, 2, ac); trait(x + r * .3f, y + r * .5f, x, y + r * .8f, 2, ac); disque2(x, y + r * .92f, .5f, r * .26f, E1); disque2(x, y + r * .92f, .5f, r * .2f, c2(SOLEIL, 255)); }
}
void tete(float x, float y, float r, const Avatar *a, bool gris) {
	uint32_t c = teinte(a->corps), ac = teinte(a->accent); if (gris) { c = melange(c, 0xAAB4C4, .8f); ac = melange(ac, 0xAAB4C4, .8f); }
	if (a->chapeau) { C2D_DrawTriangle(x - r * .75f, y - r * .45f, c2(ENCRE, 255), x + r * .75f, y - r * .45f, c2(ENCRE, 255), x, y - r * 1.75f, c2(ENCRE, 255), .5f); C2D_DrawTriangle(x - r * .55f, y - r * .5f, c2(ac, 255), x + r * .55f, y - r * .5f, c2(ac, 255), x, y - r * 1.48f, c2(ac, 255), .5f); }
	disque2(x, y, .5f, r + 1.3f, c2(ENCRE, 255)); disque2(x, y, .5f, r, c2(c, 255));
	for (int k = -1; k <= 1; k += 2) { if (gris) { rect(x + k * r * .36f - r * .2f, y - r * .05f, r * .4f, 1.4f, ENCRE, 255); continue; } ovale(x + k * r * .36f - r * .2f, y - r * .34f, .5f, r * .4f, r * .52f, c2(BLANC, 255)); disque2(x + k * r * .36f + r * .03f, y - r * .04f, .5f, r * .13f, c2(ENCRE, 255)); }
	rect(x - r * .22f, y + r * .42f, r * .44f, fmaxf(1.2f, r * .11f), ENCRE, 255);
}
void coeur(float x, float y, float s, uint32_t c) { for (int p = 0; p < 2; p++) { float t = p ? s : s + 1.6f; u32 k = p ? c2(c, 255) : c2(ENCRE, 255); disque2(x - s * .45f, y - s * .2f, .5f, t * .55f, k); disque2(x + s * .45f, y - s * .2f, .5f, t * .55f, k); C2D_DrawTriangle(x - t * .93f, y + s * .05f, k, x + t * .93f, y + s * .05f, k, x, y + t, k, .5f); } }
void icone(int id, float cx, float cy, float t) { if (id < 0 || id >= NB_ICONES || !planche) return; C2D_Image im = C2D_SpriteSheetGetImage(planche, id); float e = t / im.subtex->width; C2D_DrawImageAt(im, cx - t / 2, cy - im.subtex->height * e / 2, .5f, NULL, e, e); }
void iconeOmbre(int id, float cx, float cy, float t, float a, bool mir, uint32_t c) { if (id < 0 || id >= NB_ICONES || !planche) return; C2D_Image im = C2D_SpriteSheetGetImage(planche, id); float e = t / im.subtex->width; C2D_ImageTint ti; C2D_PlainImageTint(&ti, c2(c, 255), 1); C2D_DrawImageAtRotated(im, cx, cy, .5f, a, &ti, mir ? -e : e, e); }
void trait(float x0, float y0, float x1, float y1, float e, uint32_t c) { C2D_DrawLine(x0, y0, c2(c, 255), x1, y1, c2(c, 255), e, .5f); }
void coche(float x, float y, float s, uint32_t c) { u32 k = c2(c, 255); C2D_DrawLine(x - s * .6f, y, k, x - s * .1f, y + s * .5f, k, s * .34f, .5f); C2D_DrawLine(x - s * .1f, y + s * .5f, k, x + s * .7f, y - s * .5f, k, s * .34f, .5f); }

const char *autour(const char *nom) {          // « Au tour de Didi », « Au tour d'Angel »
	unsigned char a = nom[0], b = nom[1]; if (a >= 'a' && a <= 'z') a -= 32;
	return strchr("AEIOU", a) || (a == 0xC3 && b && strchr("\x80\x82\x88\x89\x8A\x8E\x94\xA0\xA2\xA8\xA9\xAA\xAE\xB4", b)) ? "Au tour d'" : "Au tour de ";
}
static bool dans(float x, float y, float l, float h) { return E.x >= x && E.x < x + l && E.y >= y && E.y < y + h; }
bool zone(float x, float y, float l, float h, int opt, bool *enf) {
	if (opt & B_MORT) { if (enf) *enf = false; return false; }
	int id = opt & B_SANSFOC ? 40 + sansFoc++ % 24 : nz < 39 ? nz++ : 39; zones[id].x = x; zones[id].y = y; zones[id].l = l; zones[id].h = h;
	bool d = dans(x, y, l, h), r = false;
	if (E.pose && d) { enfoncee = id; if (opt & B_RAPIDE) r = true; }
	if (E.leve && enfoncee == id && d && !(opt & B_RAPIDE)) { r = true; enfoncee = -1; }
	if (voirFoc && foc == id && (E.bas & KEY_A) && !(consomme & KEY_A)) { r = true; consomme |= KEY_A; }
	if (enf) *enf = (enfoncee == id && d && E.doigt) || (voirFoc && foc == id && (E.tenu & KEY_A));
	if (r && !(opt & B_MUET)) son(S_CLIC, .7f, 1);
	if (voirFoc && foc == id) arrondi(x - 3.5f, y - 3.5f, l + 7, h + 10, 12, 0xFFFFFF), arrondi(x - 2, y - 2, l + 4, h + 7, 11, ENCRE);
	return r;
}
bool bouton(float x, float y, float l, float h, const char *t, float px, uint32_t c, int opt) {
	bool e; h -= 4; bool r = zone(x, y, l, h, opt, &e); uint32_t f = c; if (opt & B_MORT) f = melange(c, CIEL, .65f);
	arrondi(x, y + 4, l, h, 9, melange(f, ENCRE, c == BLANC ? .16f : .30f)); float d = e ? 3 : 0; arrondi(x, y + d, l, h, 9, f);
	if (opt & B_CHOISI) { arrondi(x, y + d, l, h, 9, ENCRE); arrondi(x + 2.5f, y + d + 2.5f, l - 5, h - 5, 7, f); }
	int lum = (int)(f >> 16) * 3 + (int)(f >> 8 & 255) * 6 + (int)(f & 255); if (t && *t) { float w = largeur(px, t); if (w > l - 8) px *= (l - 8) / w; texte(x + l / 2, y + d + h / 2 - px * .56f, px, (opt & B_MORT) ? DOUX : lum > 1750 ? ENCRE : BLANC, 1, "%s", t); }
	return r;
}
