#include "rendu.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// ───────────── Fabrique ─────────────
#define MAXV 16000
#define MAXI 60000
static Som *fv; static uint16_t *fi, *fi2; static int nv, ni, ni2;
static C3D_Mtx T, pileT[8]; static int np; static uint8_t coul[4]; static bool uni, bord, deux;

void fDebut(void) {
	if (!fv) { fv = malloc(MAXV * sizeof *fv); fi = malloc(MAXI * 2); fi2 = malloc(MAXI * 2); }
	nv = ni = ni2 = 0; np = 0; uni = bord = deux = false; fRepere(); fCouleur(0xFFFFFF);
}
Maille fFin(void) {
	Maille m = {0}; m.nv = nv; m.nBord = ni; m.n = ni + ni2;
	m.v = linearAlloc(nv * sizeof(Som)); m.i = linearAlloc(m.n * 2);
	if (!m.v || !m.i) { fLibere(&m); return (Maille){0}; }
	memcpy(m.v, fv, nv * sizeof(Som)); memcpy(m.i, fi, ni * 2); memcpy(m.i + ni, fi2, ni2 * 2);
	GSPGPU_FlushDataCache(m.v, nv * sizeof(Som)); GSPGPU_FlushDataCache(m.i, m.n * 2);
	return m;
}
void fLibere(Maille *m) { if (m->v) linearFree(m->v); if (m->i) linearFree(m->i); memset(m, 0, sizeof *m); }
void fRepere(void) { Mtx_Identity(&T); }
void fSauve(void) { pileT[np++] = T; }
void fRend(void) { T = pileT[--np]; }
void fPlace(float x, float y, float z) { Mtx_Translate(&T, x, y, z, true); }
void fTourneX(float a) { Mtx_RotateX(&T, a, true); }
void fTourneY(float a) { Mtx_RotateY(&T, a, true); }
void fTourneZ(float a) { Mtx_RotateZ(&T, a, true); }
void fEchelle(float x, float y, float z) { Mtx_Scale(&T, x, y, z); }
void fCouleur(uint32_t c) { coul[0] = c >> 16; coul[1] = c >> 8; coul[2] = c; coul[3] = 255; }
void fUni(bool u) { uni = u; }
void fBord(bool b) { bord = b; }
void fDouble(bool d) { deux = d; }
uint32_t melange(uint32_t a, uint32_t b, float k) {
	uint32_t o = 0; for (int d = 0; d < 24; d += 8) { float x = a >> d & 255, y = b >> d & 255; o |= (uint32_t)borne(x + (y - x) * k + .5f, 0, 255) << d; } return o;
}
static int som(float x, float y, float z, float nx, float ny, float nz) {
	if (nv >= MAXV) return 0;
	Som *s = &fv[nv]; const C3D_FVec *r = T.r;
	s->x = r[0].x * x + r[0].y * y + r[0].z * z + r[0].w; s->y = r[1].x * x + r[1].y * y + r[1].z * z + r[1].w; s->z = r[2].x * x + r[2].y * y + r[2].z * z + r[2].w;
	// normale par la matrice des cofacteurs : juste même avec une échelle différente par axe
	float a = (r[1].y * r[2].z - r[1].z * r[2].y) * nx + (r[1].z * r[2].x - r[1].x * r[2].z) * ny + (r[1].x * r[2].y - r[1].y * r[2].x) * nz;
	float b = (r[0].z * r[2].y - r[0].y * r[2].z) * nx + (r[0].x * r[2].z - r[0].z * r[2].x) * ny + (r[0].y * r[2].x - r[0].x * r[2].y) * nz;
	float c = (r[0].y * r[1].z - r[0].z * r[1].y) * nx + (r[0].z * r[1].x - r[0].x * r[1].z) * ny + (r[0].x * r[1].y - r[0].y * r[1].x) * nz;
	float l = sqrtf(a * a + b * b + c * c); if (l < 1e-9f) l = 1;
	s->n[0] = a / l * 127; s->n[1] = b / l * 127; s->n[2] = c / l * 127; s->n[3] = uni ? 127 : 0; memcpy(s->c, coul, 4);
	return nv++;
}
static void tri(int a, int b, int c) {
	if (bord) { if (ni + 3 <= MAXI) { fi[ni++] = a; fi[ni++] = b; fi[ni++] = c; } }
	else if (ni2 + 6 <= MAXI) { fi2[ni2++] = a; fi2[ni2++] = b; fi2[ni2++] = c; if (deux) { fi2[ni2++] = a; fi2[ni2++] = c; fi2[ni2++] = b; } }
}
// Surface de révolution : p = {rayon, y, nr, ny}, de haut en bas ; angle 0 vers +z, comme les cylindres de Three.js.
static void tour(const float (*p)[4], int n, int seg, float a0, float da) {
	int b = nv;
	for (int i = 0; i < n; i++) for (int s = 0; s <= seg; s++) { float a = a0 + da * s / seg, si = sinf(a), co = cosf(a); som(p[i][0] * si, p[i][1], p[i][0] * co, p[i][2] * si, p[i][3], p[i][2] * co); }
	for (int i = 0; i + 1 < n; i++) for (int s = 0; s < seg; s++) {
		int q = b + i * (seg + 1) + s, w = q + seg + 1;
		if (p[i][0] > 1e-6f) tri(q, w, q + 1);
		if (p[i + 1][0] > 1e-6f) tri(q + 1, w, w + 1);
	}
}
void fSphereP(float r, int seg, int an, float t0, float dt) { float p[24][4]; for (int i = 0; i <= an; i++) { float t = t0 + dt * i / an; p[i][0] = r * sinf(t); p[i][1] = r * cosf(t); p[i][2] = sinf(t); p[i][3] = cosf(t); if (fabsf(p[i][0]) < 1e-5f) p[i][0] = 0; } tour(p, an + 1, seg, 0, 2 * PI_F); }
void fSphere(float r, int seg, int an) { fSphereP(r, seg, an, 0, PI_F); }
void fCapsule(float r, float h, int seg) {
	float p[16][4]; int n = 0, q = 5;
	for (int k = 0; k < 2; k++) for (int i = 0; i <= q; i++) { float t = PI_F / 2 * (i + k * q) / q; p[n][0] = r * sinf(t); p[n][1] = r * cosf(t) + (k ? -h / 2 : h / 2); p[n][2] = sinf(t); p[n][3] = cosf(t); if (fabsf(p[n][0]) < 1e-5f) p[n][0] = 0; n++; }
	tour(p, n, seg, 0, 2 * PI_F);
}
void fCylindreP(float ha, float ba, float h, int seg, bool b, float a0, float da) {
	float l = sqrtf(h * h + (ba - ha) * (ba - ha)), nr = h / l, ny = (ba - ha) / l;
	tour((float[2][4]){{ha, h / 2, nr, ny}, {ba, -h / 2, nr, ny}}, 2, seg, a0, da);
	if (b && ha > 1e-5f) tour((float[2][4]){{0, h / 2, 0, 1}, {ha, h / 2, 0, 1}}, 2, seg, a0, da);
	if (b && ba > 1e-5f) tour((float[2][4]){{ba, -h / 2, 0, -1}, {0, -h / 2, 0, -1}}, 2, seg, a0, da);
}
void fCylindre(float ha, float ba, float h, int seg, bool b) { fCylindreP(ha, ba, h, seg, b, 0, 2 * PI_F); }
void fCone(float r, float h, int seg) { fCylindre(0, r, h, seg, true); }
void fTore(float R, float r, int an, int seg, float arc) {
	int b = nv;
	for (int j = 0; j <= seg; j++) for (int i = 0; i <= an; i++) { float u = arc * j / seg, v = 2 * PI_F * i / an; som((R + r * cosf(v)) * cosf(u), (R + r * cosf(v)) * sinf(u), r * sinf(v), cosf(v) * cosf(u), cosf(v) * sinf(u), sinf(v)); }
	for (int j = 0; j < seg; j++) for (int i = 0; i < an; i++) { int q = b + j * (an + 1) + i, w = q + an + 1; tri(q, w, w + 1); tri(q, w + 1, q + 1); }
}
void fBoite(float l, float h, float p) {
	static const int N[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
	for (int f = 0; f < 6; f++) { const int *n = N[f]; int b = nv; float ux = n[1] || n[2] ? 1 : 0, uz = n[0] ? 1 : 0, vx, vy, vz;   // v = n × u
		vx = n[1] * uz; vy = n[2] * ux - n[0] * uz; vz = -n[1] * ux;
		for (int k = 0; k < 4; k++) { float a = k == 1 || k == 2 ? 1 : -1, c = k >= 2 ? 1 : -1; som((n[0] + ux * a + vx * c) * l / 2, (n[1] + vy * c) * h / 2, (n[2] + uz * a + vz * c) * p / 2, n[0], n[1], n[2]); }
		tri(b, b + 1, b + 2); tri(b, b + 2, b + 3); }
}
void fBoiteRonde(float l, float h, float p, float r) {          // une sphère dont on écarte les huit coins
	int seg = 16, an = 9, b = nv; float X = l / 2 - r, Y = h / 2 - r, Z = p / 2 - r;
	for (int i = 0; i <= an; i++) for (int s = 0; s <= seg; s++) {
		float t = PI_F * i / an, a = 2 * PI_F * (s + .5f) / seg, x = sinf(t) * sinf(a), y = cosf(t), z = sinf(t) * cosf(a); if (i == 0 || i == an) x = z = 0;
		float sx = sinf(a) > 0 ? 1 : -1, sz = cosf(a) > 0 ? 1 : -1;
		som(sx * X + x * r, (i * 2 < an ? Y : -Y) + y * r, sz * Z + z * r, x, y, z); }
	for (int i = 0; i < an; i++) for (int s = 0; s < seg; s++) { int q = b + i * (seg + 1) + s, w = q + seg + 1; tri(q, w, q + 1); tri(q + 1, w, w + 1); }
	for (int k = 0; k < 2; k++) { int q = b + (k ? an * (seg + 1) : 0); if (k) { tri(q + 2, q + 14, q + 10); tri(q + 2, q + 10, q + 6); } else { tri(q + 2, q + 10, q + 14); tri(q + 2, q + 6, q + 10); } }
}
void fProfil(const float (*q)[2], int n, int seg) {              // de bas en haut dans la version web : on l'inverse
	float p[16][4];
	for (int i = 0; i < n; i++) { int k = n - 1 - i, a = k > 0 ? k - 1 : k, b = k < n - 1 ? k + 1 : k; float dx = q[b][0] - q[a][0], dy = q[b][1] - q[a][1], l = sqrtf(dx * dx + dy * dy); p[i][0] = q[k][0]; p[i][1] = q[k][1]; p[i][2] = dy / l; p[i][3] = -dx / l; }
	tour(p, n, seg, 0, 2 * PI_F);
}
void fDisque(float r, int seg) { tour((float[2][4]){{0, 0, 0, 1}, {r, 0, 0, 1}}, 2, seg, 0, 2 * PI_F); }
void fQuad(const float p[4][3], const uint32_t c[4]) {
	float ax = p[1][0] - p[0][0], ay = p[1][1] - p[0][1], az = p[1][2] - p[0][2], bx = p[2][0] - p[0][0], by = p[2][1] - p[0][1], bz = p[2][2] - p[0][2]; int b = nv;
	for (int k = 0; k < 4; k++) { fCouleur(c[k]); som(p[k][0], p[k][1], p[k][2], ay * bz - az * by, az * bx - ax * bz, ax * by - ay * bx); }
	tri(b, b + 1, b + 2); tri(b, b + 2, b + 3);
}

// ───────────── Dessin ─────────────
C3D_RenderTarget *cGauche, *cDroite, *cBas;
static DVLB_s *dvlb; static shaderProgram_s prog; static int uVp, uMdl, uLdir, uParam, uTeinte; static C3D_Tex rampe; static Maille ombre; static C3D_Mtx VP;

static void *lisFichier(const char *n, u32 *t) { FILE *f = fopen(n, "rb"); if (!f) return NULL; fseek(f, 0, SEEK_END); *t = ftell(f); rewind(f); void *b = linearAlloc(*t); if (b) *t = fread(b, 1, *t, f); fclose(f); return b; }
void rInit(void) {
	const u32 DTF = GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO);
	cGauche = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8); cDroite = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
	cBas = C3D_RenderTargetCreate(240, 320, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
	C3D_RenderTargetSetOutput(cGauche, GFX_TOP, GFX_LEFT, DTF); C3D_RenderTargetSetOutput(cDroite, GFX_TOP, GFX_RIGHT, DTF); C3D_RenderTargetSetOutput(cBas, GFX_BOTTOM, GFX_LEFT, DTF);
	u32 t = 0; void *b = lisFichier("romfs:/scene.shbin", &t); dvlb = DVLB_ParseFile(b, t); shaderProgramInit(&prog); shaderProgramSetVsh(&prog, &dvlb->DVLE[0]);
#define U(v, n) v = shaderInstanceGetUniformLocation(prog.vertexShader, n)
	U(uVp, "vp"); U(uMdl, "mdl"); U(uLdir, "ldir"); U(uParam, "param"); U(uTeinte, "teinte");
	// Rampe du dessin animé : trois bandes, avec un passage très court entre elles
	C3D_TexInit(&rampe, 64, 8, GPU_RGBA8); u32 *px = rampe.data;
	for (int y = 0; y < 8; y++) for (int x = 0; x < 64; x++) {
		float u = (x + .5f) / 64, a = lisse((u - .40f) / .05f), c = lisse((u - .60f) / .05f), v[3] = {.66f + .20f * a + .14f * c, .68f + .19f * a + .13f * c, .78f + .13f * a + .09f * c};
		int m = (x & 1) | (y & 1) << 1 | (x & 2) << 1 | (y & 2) << 2 | (x & 4) << 2 | (y & 4) << 3;
		px[(x >> 3) * 64 + m] = (u32)(v[0] * 255) << 24 | (u32)(v[1] * 255) << 16 | (u32)(v[2] * 255) << 8 | 255; }
	C3D_TexFlush(&rampe); C3D_TexSetFilter(&rampe, GPU_LINEAR, GPU_LINEAR); C3D_TexSetWrap(&rampe, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
	fDebut(); fUni(true); fDisque(1, 18); ombre = fFin();
}
void rFin(void) { fLibere(&ombre); C3D_TexDelete(&rampe); shaderProgramFree(&prog); DVLB_Free(dvlb); }
void rVue(const Camera *c, float iod) {
	C3D_Mtx pr, vw;
	Mtx_PerspStereoTilt(&pr, C3D_AngleFromDegrees(c->fov), 400.f / 240, .3f, 90, iod, sqrtf((c->x - c->vx) * (c->x - c->vx) + (c->y - c->vy) * (c->y - c->vy) + (c->z - c->vz) * (c->z - c->vz)) * .85f, false);
	Mtx_LookAt(&vw, FVec3_New(c->x, c->y, c->z), FVec3_New(c->vx, c->vy, c->vz), FVec3_New(0, 1, 0), false); Mtx_Multiply(&VP, &pr, &vw);
	C3D_BindProgram(&prog);
	C3D_AttrInfo *a = C3D_GetAttrInfo(); AttrInfo_Init(a); AttrInfo_AddLoader(a, 0, GPU_FLOAT, 3); AttrInfo_AddLoader(a, 1, GPU_BYTE, 4); AttrInfo_AddLoader(a, 2, GPU_UNSIGNED_BYTE, 4);
	C3D_TexBind(0, &rampe); for (int i = 0; i < 6; i++) C3D_TexEnvInit(C3D_GetTexEnv(i));
	C3D_TexEnv *e = C3D_GetTexEnv(0); C3D_TexEnvSrc(e, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0); C3D_TexEnvFunc(e, C3D_Both, GPU_MODULATE);
	C3D_AlphaTest(false, GPU_ALWAYS, 0); C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_ONE, GPU_ONE);
	C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uVp, &VP); C3D_FVUnifSet(GPU_VERTEX_SHADER, uLdir, -.37f, .74f, .56f, 0);
}
void rMaille(const Maille *m, const C3D_Mtx *p, uint32_t c, float al, float ep) {
	if (!m->n) return;
	C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uMdl, p);
	C3D_BufInfo *b = C3D_GetBufInfo(); BufInfo_Init(b); BufInfo_Add(b, m->v, sizeof(Som), 3, 0x210);
	C3D_DepthTest(true, GPU_GREATER, al < 1 ? GPU_WRITE_COLOR : GPU_WRITE_ALL);
	C3D_CullFace(GPU_CULL_BACK_CCW); C3D_FVUnifSet(GPU_VERTEX_SHADER, uParam, 0, 0, 0, 0);
	C3D_FVUnifSet(GPU_VERTEX_SHADER, uTeinte, (c >> 16) / 255.f, (c >> 8 & 255) / 255.f, (c & 255) / 255.f, al);
	C3D_DrawElements(GPU_TRIANGLES, m->n, C3D_UNSIGNED_SHORT, m->i);
	if (ep > 0 && m->nBord) {
		C3D_CullFace(GPU_CULL_FRONT_CCW); C3D_FVUnifSet(GPU_VERTEX_SHADER, uParam, ep, 1, 0, 0);
		C3D_TexEnv *e = C3D_GetTexEnv(0); C3D_TexEnvSrc(e, C3D_RGB, GPU_CONSTANT, 0, 0); C3D_TexEnvFunc(e, C3D_RGB, GPU_REPLACE); C3D_TexEnvColor(e, 0xFF000000 | (ENCRE & 255) << 16 | (ENCRE & 0xFF00) | ENCRE >> 16);
		C3D_DrawElements(GPU_TRIANGLES, m->nBord, C3D_UNSIGNED_SHORT, m->i);
		e = C3D_GetTexEnv(0); C3D_TexEnvInit(e); C3D_TexEnvSrc(e, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0); C3D_TexEnvFunc(e, C3D_Both, GPU_MODULATE);
	}
}
C3D_Mtx pose(float x, float y, float z, float ry, float s) { C3D_Mtx m; Mtx_Identity(&m); Mtx_Translate(&m, x, y, z, true); if (ry) Mtx_RotateY(&m, ry, true); if (s != 1) Mtx_Scale(&m, s, s, s); return m; }
void rOmbre(float x, float y, float z, float r, float f) { C3D_Mtx m = pose(x, y + .02f, z, 0, r); rMaille(&ombre, &m, 0x10204A, .30f * f, 0); }
