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
