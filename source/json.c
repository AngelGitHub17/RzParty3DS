#include "json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static Js *N; static int n, cap; static char *p;
#define MAXN 80000
static int neuf(JsType t) {
	if (n >= cap) { int c = cap ? cap * 2 : 1024; if (c > MAXN) return -1; Js *q = realloc(N, c * sizeof *N); if (!q) return -1; N = q; cap = c; }
	N[n] = (Js){.type = t, .fils = -1, .suiv = -1}; return n++;
}
static void blancs(void) { while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') p++; }
static int hex4(void) { int v = 0; for (int i = 0; i < 4; i++) { char c = *p; int d = c >= '0' && c <= '9' ? c - '0' : (c | 32) >= 'a' && (c | 32) <= 'f' ? (c | 32) - 'a' + 10 : -1; if (d < 0) return -1; v = v * 16 + d; p++; } return v; }
static char *chaine(void) {                    // p sur le guillemet ouvrant ; la version décodée est toujours plus courte
	char *deb = ++p, *o = p;
	while (*p != '"') {
		if (!*p) return NULL;
		if (*p != '\\') { *o++ = *p++; continue; }
		p++; char c = *p++; int v;
		switch (c) {
			case 'n': *o++ = '\n'; break; case 't': *o++ = '\t'; break; case 'r': *o++ = '\r'; break; case 'b': *o++ = '\b'; break; case 'f': *o++ = '\f'; break;
			case 'u': v = hex4(); if (v < 0) return NULL;
				if (v >= 0xD800 && v < 0xDC00 && p[0] == '\\' && p[1] == 'u') { p += 2; int b = hex4(); if (b < 0) return NULL; v = 0x10000 + ((v - 0xD800) << 10) + (b - 0xDC00); }
				if (v < 0x80) *o++ = v ? v : ' '; else if (v < 0x800) { *o++ = 0xC0 | v >> 6; *o++ = 0x80 | (v & 63); } else if (v < 0x10000) { *o++ = 0xE0 | v >> 12; *o++ = 0x80 | (v >> 6 & 63); *o++ = 0x80 | (v & 63); } else { *o++ = 0xF0 | v >> 18; *o++ = 0x80 | (v >> 12 & 63); *o++ = 0x80 | (v >> 6 & 63); *o++ = 0x80 | (v & 63); }
				break;
			case 0: return NULL;
			default: *o++ = c;
		}
	}
	p++; *o = 0; return deb;
}
static int valeur(int prof) {
	if (prof > 40) return -1;
	blancs();
	if (*p == '{' || *p == '[') {
		bool obj = *p == '{'; char fin = obj ? '}' : ']'; int moi = neuf(obj ? JS_OBJET : JS_LISTE), der = -1; if (moi < 0) return -1;
		p++; blancs(); if (*p == fin) { p++; return moi; }
		for (;;) {
			char *cle = NULL; blancs(); if (obj) { if (*p != '"' || !(cle = chaine())) return -1; blancs(); if (*p++ != ':') return -1; }
			int f = valeur(prof + 1); if (f < 0) return -1;
			N[f].cle = cle; if (der < 0) N[moi].fils = f; else N[der].suiv = f; der = f;
			blancs(); if (*p == ',') { p++; continue; } if (*p == fin) { p++; return moi; } return -1;
		}
	}
	if (*p == '"') { char *s = chaine(); if (!s) return -1; int i = neuf(JS_TEXTE); if (i >= 0) N[i].txt = s; return i; }
	if (!strncmp(p, "true", 4)) { p += 4; return neuf(JS_VRAI); }
	if (!strncmp(p, "false", 5)) { p += 5; return neuf(JS_FAUX); }
	if (!strncmp(p, "null", 4)) { p += 4; return neuf(JS_NUL); }
	char *f; double v = strtod(p, &f); if (f == p) return -1;
	p = f; int i = neuf(JS_NOMBRE); if (i >= 0) N[i].num = v; return i;
}
const Js *jsLis(char *t) { n = 0; p = t; int r = valeur(0); return r < 0 ? NULL : &N[r]; }
const Js *jsFils(const Js *o) { return o && o->fils >= 0 ? &N[o->fils] : NULL; }
const Js *jsSuiv(const Js *o) { return o && o->suiv >= 0 ? &N[o->suiv] : NULL; }
const Js *jsCle(const Js *o, const char *c) { if (!o || o->type != JS_OBJET) return NULL; for (const Js *f = jsFils(o); f; f = jsSuiv(f)) if (f->cle && !strcmp(f->cle, c)) return f; return NULL; }
double jsNum(const Js *o, double d) { return o && o->type == JS_NOMBRE ? o->num : d; }
bool jsVrai(const Js *o) { return o && o->type == JS_VRAI; }
const char *jsTxt(const Js *o) { return o && o->type == JS_TEXTE ? o->txt : ""; }
int jsTaille(const Js *o) { int k = 0; for (const Js *f = jsFils(o); f; f = jsSuiv(f)) k++; return k; }
void jsEchappe(char *d, int t, const char *s) {
	char *f = d + t - 8; *d++ = '"';
	for (; *s && d < f; s++) { unsigned char c = *s; if (c == '"' || c == '\\') { *d++ = '\\'; *d++ = c; } else if (c < 32) d += sprintf(d, "\\u%04x", c); else *d++ = c; }
	*d++ = '"'; *d = 0;
}
