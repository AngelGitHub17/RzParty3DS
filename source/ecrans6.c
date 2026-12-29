// Succès : suivi pendant les parties, annonce sur l'écran du haut, liste, et choix d'un chapeau ou d'un accessoire dans l'éditeur.
#include "outilsecrans.h"
#include "succes.h"
_Static_assert(64 + MAXPROFILS * sizeof(Compteurs) <= sizeof S.reserve, "plus de place dans la sauvegarde");
static Compteurs *compteurs(int p) { return p >= 0 && p < MAXPROFILS ? (Compteurs *)(S.reserve + 64 + p * sizeof(Compteurs)) : NULL; }
static int profilDe(int i) { if (i < 0 || i >= P.n || P.j[i].bot || demo) return -1; int p = distant() ? (i == P.moi ? J.moi : -1) : P.j[i].profil; return p < S.nProfils ? p : -1; }      // le personnage de cette console qui joue à cette place
void succesNeuf(int p) { Compteurs *c = compteurs(p); if (c) memset(c, 0, sizeof *c); }

// ── Suivi : appelé une fois à l'arrivée des résultats, puis du podium ──
static struct { uint8_t profil, k; } file[24]; static int nFile; static float annonceA = -9;
void succesResultats(void) { for (int i = 0; i < P.n; i++) { Compteurs *c = compteurs(profilDe(i)); if (c && P.participe[i] && !(P.enLigne && LG.autre)) succesManche(c, P.m.id, P.place[i] == 0); } }
void succesPodium(void) {
	int r[MAXJ] = {0}; bool so = P.so.actif && P.so.finie; if (so) soireeRangs(&P, r);
	for (int i = 0; i < P.n; i++) { int p = profilDe(i); Compteurs *c = compteurs(p); if (!c) continue; S.p[p].parties++; S.p[p].victoires += P.gagnant[i];
		uint32_t n = succesPartie(c, S.p[p].parties, S.p[p].victoires, P.enLigne && LG.autre ? -1 : (int)P.mode, P.gagnant[i], so ? r[i] ? 1 : 2 : 0); for (int cadeau = 1; cadeau >= 0; cadeau--) for (int k = 0; k < NB_SUCCES; k++) if (n >> k & 1 && !!SUCCES[k].cadeau == cadeau && nFile < 24) { file[nFile].profil = p; file[nFile++].k = k; } }      // ceux qui offrent quelque chose d'abord
	sauveEcrit(); annonceA = temps + 1.8f;
}
static Avatar porte(Avatar a, int k) { if (SUCCES[k].chapeau) a.chapeau = SUCCES[k].chapeau; if (SUCCES[k].extra) a.extra = SUCCES[k].extra; return a; }
void succesHaut(void) {
	static bool sonne; if (!nFile) return; if (ecran != A_PARTIE) { nFile = 0; return; } float t = temps - annonceA; if (t < 0) { sonne = false; return; } if (t > 3.6f) { nFile--; memmove(file, file + 1, nFile * sizeof file[0]); annonceA = temps + .25f; sonne = false; return; }
	if (!sonne) { sonne = true; son(S_DORE, .9f, 1.2f); } int k = file[0].k; const Profil *p = &S.p[file[0].profil]; const Succes *s = &SUCCES[k]; float y = 158 + 90 * (1 - fminf(1, t * 5)); Avatar a = porte(p->av, k); char b[90];
	arrondi(38, y, 324, 74, 14, SOLEIL); arrondi(41, y + 3, 318, 68, 12, 0x2B2160); portrait(76, y + 44, 17, &a); snprintf(b, sizeof b, "Succès de %s", p->nom); texteA(112, y + 7, 13, BLANC, 0, 238, b); texteA(112, y + 22, 21, SOLEIL, 0, 238, s->nom);
	if (s->cadeau) snprintf(b, sizeof b, "Débloqué : %s", s->cadeau); else snprintf(b, sizeof b, "%s", s->but); texteA(112, y + 48, 14, BLANC, 0, 238, b);
}

// ── La liste ──
static void cadenas(float x, float y, float s, uint32_t c) { arrondi(x - s * .32f, y - s * .5f, s * .64f, s * .7f, s * .3f, c); arrondi(x - s * .17f, y - s * .34f, s * .34f, s * .5f, s * .16f, BLANC); arrondi(x - s * .45f, y - s * .06f, s * .9f, s * .62f, s * .14f, c); }
void succesBas(int p, bool retour) {                    // retour : le bouton « Retour » vient d'être touché
	static int page; Compteurs *c = compteurs(p); char b[80]; if (retour || !c) { page = 0; return; }
	int n = __builtin_popcount(c->faits); snprintf(b, sizeof b, "Succès : %d sur %d", n, NB_SUCCES); fond(); entete(b);
	for (int q = 0; q < 4; q++) { int k = page * 4 + q; const Succes *s = &SUCCES[k]; bool ok = c->faits >> k & 1; int v = succesValeur(c, S.p[p].parties, S.p[p].victoires, k); float y = 32 + q * 41; carte(6, y, 308, 36, ok ? 0xFFF1C4 : BLANC);
		Avatar a = porte(S.p[p].av, k); if (s->cadeau) { if (!ok) a.corps = a.accent = 11; portrait(28, y + 23, 9.5f, &a); } else if (ok) coche(28, y + 18, 15, VERT); else cadenas(28, y + 17, 17, 0xAAB9CC);
		texteA(52, y + 2, 15.5f, ENCRE, 0, 150, s->nom); texteA(52, y + 19, 12, DOUX, 0, s->cadeau ? 160 : 180, s->but); if (s->cadeau) texteA(306, y + 19, 12, ok ? 0x16803F : DOUX, 2, 92, s->cadeau);
		if (ok) texte(306, y + 3, 13, 0x16803F, 2, "Réussi !"); else { snprintf(b, sizeof b, "%d/%d", v, s->cible); texte(306, y + 3, 12, DOUX, 2, "%s", b); arrondi(212, y + 7, 52, 7, 3.5f, 0xDDEBF6); if (v) arrondi(212, y + 7, fmaxf(7, 52.f * v / s->cible), 7, 3.5f, VERT); } }
	snprintf(b, sizeof b, "Page %d sur 4", page + 1); if (bouton(90, 203, 140, 33, b, 15, SOLEIL, 0) || (E.bas & (KEY_L | KEY_R))) { page = (page + (E.bas & KEY_L ? 3 : 1)) % 4; son(S_GLISSE, .6f, 1); }
}

// ── Éditeur : les chapeaux et les accessoires se choisissent sur le personnage lui-même ──
static char indice[90]; static float indiceA = -9;
void editPieces(bool extra, uint8_t *v, int profil) {
	int n = extra ? NB_EXTRAS : NB_CHAPEAUX, cols = 4; float l = 217.f / cols, h = extra ? 75 : 38; const Compteurs *c = compteurs(profil);
	for (int i = 0; i < n; i++) { float x = 98 + (i % cols) * l, y = 34 + (i / cols) * h; bool ok = succesPorte(c, extra, i), e; if (zone(x + 1, y, l - 2, h - 2, 0, &e)) { if (ok) *v = i; else { const Succes *s = &SUCCES[succesPour(extra, i)]; snprintf(indice, sizeof indice, "%s : %s", s->cadeau, s->but); indiceA = temps; son(S_BLOQUE, .6f, 1); } }
		arrondi(x + 2, y + 1, l - 4, h - 3, 8, *v == i ? SOLEIL : ok ? NUAGE : 0xD3DEE9); Avatar a = avEdit; if (extra) a.extra = i; else a.chapeau = i; if (!ok) { a.corps = a.accent = 11; } portrait(x + l / 2, y + h * (extra ? .64f : .68f), extra ? 14 : 9.8f, &a); if (!ok) cadenas(x + l - 11, y + h - 11, 12, ENCRE); }
	if (temps - indiceA < 3.2f) { arrondi(98, 164, 217, 28, 9, ENCRE); texteA(206, 170, 14, BLANC, 1, 205, indice); }
}
void editNettoie(int profil) { const Compteurs *c = compteurs(profil); if (!succesPorte(c, false, avEdit.chapeau)) avEdit.chapeau = 0; if (!succesPorte(c, true, avEdit.extra)) avEdit.extra = 0; }
