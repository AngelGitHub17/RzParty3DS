#include "appli.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
static const char *N[NB_SONS] = {"clic", "valide", "retour", "juste", "faux", "bip", "go", "tape", "vide", "dore", "taupe", "saut", "chute", "glisse", "marche", "bloque", "tic", "manche", "coeur", "bravo", "declic", "plouf", "pas", "bete0", "bete1", "bete2", "bete3", "bete4", "bete5", "bete6", "bete7", "cloche"};
static const char *NM[NB_MUS] = {"menu", "jeu", "podium"};
static void *d[NB_SONS], *dm[NB_MUS]; static u32 n[NB_SONS]; static ndspWaveBuf wb[24]; static bool ok; static int mus = -1; static float vMus, v[NB_MUS]; static int suiv;
static void *lis(const char *f, u32 *t) { FILE *g = fopen(f, "rb"); if (!g) return NULL; fseek(g, 0, SEEK_END); *t = ftell(g); rewind(g); void *b = linearAlloc(*t); if (b) { fread(b, 1, *t, g); DSP_FlushDataCache(b, *t); } fclose(g); return b; }
static void vol(int c, float a) { float m[12] = {a, a}; ndspChnSetMix(c, m); }
void sonInit(void) {
	if (R_FAILED(ndspInit())) return;
	ok = true; ndspSetOutputMode(NDSP_OUTPUT_STEREO); char f[64]; u32 t;
	for (int i = 0; i < NB_SONS; i++) { snprintf(f, 64, "romfs:/s_%s.raw", N[i]); d[i] = lis(f, &n[i]); }
	for (int i = 0; i < NB_MUS; i++) { snprintf(f, 64, "romfs:/m_%s.raw", NM[i]); dm[i] = lis(f, &t); if (!dm[i]) continue; ndspChnReset(i); ndspChnSetInterp(i, NDSP_INTERP_LINEAR); ndspChnSetRate(i, 22050); ndspChnSetFormat(i, NDSP_FORMAT_STEREO_PCM16); vol(i, 0);
		wb[i].data_vaddr = dm[i]; wb[i].nsamples = t / 4; wb[i].looping = true; }
}
void sonFin(void) { if (ok) ndspExit(); }
void son(int s, float a, float ton) {
	if (!ok || !d[s] || !S.bruits) return;
	int c = 3 + suiv; suiv = (suiv + 1) % 16; ndspChnWaveBufClear(c); ndspChnReset(c); ndspChnSetInterp(c, NDSP_INTERP_LINEAR); ndspChnSetRate(c, 22050 * ton); ndspChnSetFormat(c, NDSP_FORMAT_MONO_PCM16); vol(c, a * .8f);
	memset(&wb[c], 0, sizeof wb[c]); wb[c].data_vaddr = d[s]; wb[c].nsamples = n[s] / 2; ndspChnWaveBufAdd(c, &wb[c]);
}
void musique(int m, float a) { if (m != mus && m >= 0 && ok && dm[m]) { ndspChnWaveBufClear(m); ndspChnWaveBufAdd(m, &wb[m]); v[m] = 0; } mus = m; vMus = a; }
void sonMaj(float dt) { if (!ok) return; for (int i = 0; i < NB_MUS; i++) { float c = i == mus && S.musique ? vMus * .55f : 0; v[i] += (c - v[i]) * fminf(1, dt * 5); if (i != mus && v[i] < .01f && v[i] > 0) { v[i] = 0; ndspChnWaveBufClear(i); } vol(i, v[i]); } }
