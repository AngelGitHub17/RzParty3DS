// Neuf modes d'ambiance : Bombe à mots, Test d'amitié, L'intrus, Trios, Bateau d'équilibre, Baratin, Gribouillis, Cris en folie, Cache-cache.
// Règles et durées reprises de packages/server/src/game/modes/{mots,amitie,intrus,trios,bateau,baratin,dessin,cris,cache}.ts.
// Une réponse secrète à plusieurs sur une même console passe par demandeA() : l'écran « passe la console » s'affiche d'abord (T->secret).
#include "outilsmodes.h"
static void encore(Partie *P, uint32_t fini) {           // au suivant qui doit répondre en secret, ou les bots répondent tout de suite ; fini : qui a déjà répondu
	if (!partage(P)) return; TOUS(k) if (!P->j[k].bot && !(fini >> k & 1)) { demandeA(P, k); return; } T->aQui = -1; T->pas++; TOUS(k) if (!(fini >> k & 1) && T->botA[k]) T->botA[k] = P->t ? P->t : 1;
}
static uint32_t repondu(const Partie *P) { uint32_t m = 0; TOUS(i) if (T->choix[i] >= 0) m |= 1u << i; return m; }
static void refuse(Partie *P, int i, int pourquoi) { T->refus = pourquoi; T->refusDe = i; T->refusA = P->t; T->rev++; }
static uint32_t rapide(const Partie *P, float normal, float vite) { return presse(P) ? vite : normal; }

// ───────────── Comparer des textes ─────────────
void normalise(const char *s, char *d, int n) {          // minuscules sans accents, lettres et chiffres ; les apostrophes deviennent des espaces
	static const char T1[65] = "aaaaaaaceeeeiiiidnooooo ouuuuy saaaaaaaceeeeiiiidnooooo ouuuuy y"; int k = 0; const unsigned char *p = (const unsigned char *)s;
	while (*p && k < n - 2) { unsigned c = *p++; if (c == 0xC3 && *p) { c = *p++; c = c == 0x86 || c == 0xA6 ? 'a' : T1[c & 63]; } else if (c == 0xC5 && *p) { if (*p == 0x92 || *p == 0x93) { d[k++] = 'o'; c = 'e'; } else c = 0; p++; } else if (c == 0xE2 && p[0] && p[1]) { c = p[0] == 0x80 && p[1] == 0x99 ? ' ' : 0; p += 2; } else if (c >= 0xC0) { while ((*p & 0xC0) == 0x80) p++; c = 0; } if (c >= 'A' && c <= 'Z') c += 32; if (c == '\'') c = ' '; if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || (c == ' ' && k && d[k - 1] != ' ')) d[k++] = c; }
	while (k && d[k - 1] == ' ') k--; d[k] = 0;
}
static void nu(const char *s, char *d, int n, bool large) {      // sans article ni espace
	static const char *A[] = {"de la ", "de l ", "le ", "la ", "les ", "l ", "un ", "une ", "des ", "du ", "de ", "d ", "leur ", "leurs ", "sa ", "son ", "ses "}; char b[100]; normalise(s, b, sizeof b); char *p = b; for (int i = 0; i < (large ? 17 : 10); i++) if (!strncmp(p, A[i], strlen(A[i]))) { p += strlen(A[i]); break; } int k = 0; for (; *p && k < n - 1; p++) if (*p != ' ' && *p != '-') d[k++] = *p; d[k] = 0;
}
bool memeReponse(const char *a, const char *b) { char x[80], y[80]; nu(a, x, 80, true); nu(b, y, 80, true); int n = strlen(x), m = strlen(y); if (n && x[n - 1] == 's') x[n - 1] = 0; if (m && y[m - 1] == 's') y[m - 1] = 0; return !strcmp(x, y); }
int jugeMot(const char *g, const char *w) {
	char x[80], y[80]; nu(g, x, 80, false); nu(w, y, 80, false); int n = strlen(x), m = strlen(y); if (!n) return 0; if (!strcmp(x, y) || (n == m + 1 && x[m] == 's' && !strncmp(x, y, m)) || (m == n + 1 && y[n] == 's' && !strncmp(x, y, n))) return 2; if (m < 4 || abs(n - m) > 1) return 0;
	int l[81]; for (int j = 0; j <= m; j++) l[j] = j; for (int i = 1; i <= n; i++) { int diag = l[0]; l[0] = i; for (int j = 1; j <= m; j++) { int h = l[j], v = diag + (x[i - 1] != y[j - 1]); if (h + 1 < v) v = h + 1; if (l[j - 1] + 1 < v) v = l[j - 1] + 1; diag = h; l[j] = v; } } return l[m] == 1;
}
static int lettres(const char *m) { int n = 0; for (; *m; m++) n += (*m & 0xC0) != 0x80; return n; }
static bool estLettre(unsigned char c) { return c >= 0xC0 || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'); }
void masqueMot(const char *mot, uint32_t montre, char *d, int n) { int k = 0, i = 0; while (*mot && k < n - 4) { int l = 1; while ((mot[l] & 0xC0) == 0x80) l++; if (estLettre(*mot) && !(montre >> i & 1)) d[k++] = '_'; else { memcpy(d + k, mot, l); k += l; } mot += l; i++; } d[k] = 0; }
static void copieT(char *d, int n, const char *s) { int k = strlen(s); if (k >= n) { k = n - 1; while (k > 0 && (s[k] & 0xC0) == 0x80) k--; } memmove(d, s, k); d[k] = 0; }

// ───────────── Bombe à mots ───────────── aQui : qui tient la bombe ; score : nombre de BOUM
#define M (&P->x.mots)
static void motsA(Partie *P, int i) { M->attente = M->deja = false; M->mot[0] = 0; memset(M->votes, 0, sizeof M->votes); memset(T->botA, 0, sizeof T->botA); T->aQui = i; phase(P, MT_JOUE, 0); if (P->j[i].bot) botPlusTard(P, i, 3500 * (.6f + hasard(ALEA) * .8f), 0); }
static void motsBombe(Partie *P) { if (T->tour >= modeOption(P)) { gagnants(P, true); return; } M->cat = M->cats[T->tour % NB_CATS]; T->tour++; M->nDits = 0; T->seul = -1; T->chaleur = 0; T->meche = 22000 + hasard(ALEA) * 16000; T->boum = P->t + T->meche; motsA(P, entier(ALEA, 0, P->n - 1)); }
static void motsDebut(Partie *P) { remplit(M->ordre, P->n); melange(ALEA, M->ordre, P->n); remplit(M->cats, NB_CATS); melange(ALEA, M->cats, NB_CATS); motsBombe(P); }
static bool motDit(const EtatMots *m, const char *w) { char a[TEXTE], b[TEXTE]; normalise(w, a, TEXTE); for (int k = 0; k < m->nDits && k < 24; k++) { normalise(m->dits[k], b, TEXTE); if (!strcmp(a, b)) return true; } return false; }
static void motsPropose(Partie *P, const char *w, bool parle) { copieT(M->mot, TEXTE, w); M->parle = parle; M->attente = true; memset(M->votes, 0, sizeof M->votes); T->fin = P->t + 4000; T->rev++; TOUS(k) if (k != T->aQui && P->j[k].bot) botPlusTard(P, k, 1200 * (.5f + hasard(ALEA)), 0); }
static void motsRegle(Partie *P, bool oui) {
	int i = T->aQui; if (!oui) { M->attente = false; T->fin = 0; refuse(P, i, RF_MOT); if (P->j[i].bot) botPlusTard(P, i, 2500, 0); return; }
	copieT(M->dits[M->nDits % 24], 24, M->parle ? "(dit à voix haute)" : M->mot); M->nDits++; int k = 0; while (M->ordre[k] != i) k++; T->adv = i; motsA(P, M->ordre[(k + 1) % P->n]);
}
static void motsCompte(Partie *P) { int o = 0, c = 0, n = P->n - 1; TOUS(k) if (k != T->aQui) { o += M->votes[k] > 0; c += M->votes[k] < 0; } T->rev++; if (c * 2 > n) motsRegle(P, false); else if (o + c == n) motsRegle(P, true); }
static void motsJoue(Partie *P, int i, int v) {          // 1 : dit à voix haute ; 10 / 11 : je refuse / j'accepte ; 21 : la tablée refuse (une seule console)
	if (T->phase != MT_JOUE) return; if (v == 1 && i == T->aQui && !M->attente) motsPropose(P, "", true); else if (v == 21 && M->attente && !P->reseau) motsRegle(P, false); else if ((v == 10 || v == 11) && M->attente && i != T->aQui) { M->votes[i] = v == 11 ? 1 : -1; motsCompte(P); }
}
static void motsEcrit(Partie *P, int i, const char *s) { char b[TEXTE]; normalise(s, b, TEXTE); if (T->phase != MT_JOUE || i != T->aQui || M->attente || !b[0]) return; if (motDit(M, s)) { refuse(P, i, RF_DEJA); return; } motsPropose(P, s, false); }
static void motsTick(Partie *P) {
	if (T->phase == MT_BOUM) { if (P->t >= T->fin) motsBombe(P); return; } uint32_t r = reste(T->boum, P->t); T->chaleur = r < T->meche * .25f ? 2 : r < T->meche * .55f ? 1 : 0;
	if (!r) { int i = T->aQui; P->j[i].score++; T->seul = i; T->aQui = -1; M->attente = false; phase(P, MT_BOUM, 3000); return; }
	const CategorieMots *c = &CATEGORIES[M->cat]; TOUS(i) if (aBot(P, i)) { if (i == T->aQui) { if (M->attente) continue; int l[20], n = 0; for (int k = 0; k < 20; k++) if (!motDit(M, c->mots[k])) l[n++] = k; motsPropose(P, n ? c->mots[l[entier(ALEA, 0, n - 1)]] : "euh...", false); return; }
		if (M->attente) { bool connu = M->parle; char a[TEXTE], b[TEXTE]; normalise(M->mot, a, TEXTE); for (int k = 0; k < 20 && !connu; k++) { normalise(c->mots[k], b, TEXTE); connu = !strcmp(a, b); } M->votes[i] = connu || hasard(ALEA) < .7f ? 1 : -1; int q = T->aQui, av = T->pas; motsCompte(P); if (T->aQui != q || T->pas != av || !M->attente) return; } }
	if (M->attente && P->t >= T->fin) motsRegle(P, true);
}

// ───────────── Test d'amitié ─────────────
#define A (&P->x.am)
int amitieTaux(const Partie *P, int a, int b) { int n = A->poses; if (!n) return 0; int v = (A->accord[a][b] * 100 + n / 2) / n; return v > 100 ? 100 : v; }
static void amitieScores(Partie *P) { TOUS(i) { int m = 0; TOUS(k) if (k != i && amitieTaux(P, i, k) > m) m = amitieTaux(P, i, k); P->j[i].score = m; } }
static void amitieFin(Partie *P) { int m = -1; TOUS(a) for (int b = 0; b < a; b++) if (amitieTaux(P, a, b) > m) m = amitieTaux(P, a, b); TOUS(a) { P->gagnant[a] = false; TOUS(b) if (a != b && amitieTaux(P, a, b) == m) P->gagnant[a] = true; } partiePodium(P); }
static void amitieTour(Partie *P) {
	if (T->tour >= modeOption(P)) { T->aQui = -1; T->moteur = 1; partieMini(P, tousMasque(P), -1); return; } T->tour++; A->estQui = T->tour % 3 == 0; A->question = A->estQui ? A->qui[(T->tour / 3 - 1) % NB_QUI] : A->dil[T->tour % NB_DILEMMES]; memset(T->botA, 0, sizeof T->botA);
	if (A->estQui) copieT(A->texte, 96, QUI_DE_NOUS[A->question]); else { const Dilemme *d = &DILEMMES[A->question]; copieT(A->texte, 96, d->texte); copieT(A->a, 24, d->a); copieT(A->b, 24, d->b); }
	TOUS(i) { T->choix[i] = -1; if (P->j[i].bot) botPlusTard(P, i, 2500 * (.5f + hasard(ALEA)), A->estQui ? entier(ALEA, 0, P->n - 1) : hasard(ALEA) >= .35f + A->gout[i] * .3f); } T->aQui = -1; phase(P, AM_REPOND, P->reseau ? 20000 : 0); encore(P, 0);
}
static void amitieDebut(Partie *P) { remplit(A->dil, NB_DILEMMES); melange(ALEA, A->dil, NB_DILEMMES); remplit(A->qui, NB_QUI); melange(ALEA, A->qui, NB_QUI); TOUS(i) A->gout[i] = hasard(ALEA); phase(P, AM_INTRO, 2500); }
static void amitieJoue(Partie *P, int i, int v) { if (T->phase != AM_REPOND || v < 0 || v >= (A->estQui ? P->n : 2) || T->choix[i] >= 0) return; T->choix[i] = v; T->rev++; if (i == T->aQui) encore(P, repondu(P)); if (repondu(P) == tousMasque(P)) T->fin = P->t + 600; }
static void amitieTick(Partie *P) {
	if (T->phase == AM_REPOND) TOUS(i) if (aBot(P, i)) amitieJoue(P, i, T->botV[i]); if (!T->fin || P->t < T->fin) return;
	switch (T->phase) { case AM_INTRO: amitieTour(P); break; case AM_REPOND: A->poses++; TOUS(a) TOUS(b) if (a != b && T->choix[a] >= 0 && T->choix[a] == T->choix[b]) A->accord[a][b]++; amitieScores(P); T->aQui = -1; phase(P, AM_REVELE, 5000); break; case AM_REVELE: amitieTour(P); break; default: amitieFin(P); }
}
static void amitieResultat(Partie *P) { A->poses += 3; TOUS(a) TOUS(b) if (a != b) { int e = 3 - abs(P->place[a] - P->place[b]); if (e > 0) A->accord[a][b] += e; } amitieScores(P); }
static void amitieSuite(Partie *P) { T->aQui = -1; phase(P, AM_FINAL, 10000); }

// ───────────── L'intrus ─────────────
#define I_ (&P->x.in)
static const uint8_t JEUX_INTRUS[15] = {MG_VAETVIENT, MG_COUPDOEIL, MG_VISAGE, MG_ZAPPEUR, MG_PAIRES, MG_CALCUL, MG_MEMOIRE, MG_AIGUILLAGES, MG_ESCALIER, MG_PUZZLE, MG_COULEURS, MG_OMBRES, MG_GLACES, MG_GOBELETS, MG_MOUTON};
static void intrusTour(Partie *P) { P->tricheur = -1; if (T->tour >= modeOption(P)) { gagnants(P, false); return; } I_->tricheur = I_->ordre[T->tour % P->n]; T->tour++; memset(I_->gains, 0, sizeof I_->gains); T->aQui = -1; phase(P, IN_BRIEF, partage(P) ? 0 : 6000); if (partage(P)) demandeA(P, suivantHumain(P, -1)); }
static void intrusDebut(Partie *P) { remplit(I_->ordre, P->n); melange(ALEA, I_->ordre, P->n); intrusTour(P); }
static void intrusMini(Partie *P) { int l[15], n = 0; for (int e = 0; e < 2 && !n; e++) for (int k = 0; k < 15; k++) { int g = JEUX_INTRUS[k]; if ((e || P->choisis[g]) && g != P->dernierMini && !(partage(P) && ensemble(g))) l[n++] = g; } T->aQui = -1; P->tricheur = I_->tricheur; partieMini(P, tousMasque(P), l[entier(ALEA, 0, n - 1)]); }
static void intrusResultat(Partie *P) { TOUS(i) { P->gain[i] = P->place[i] < 3 ? 3 - P->place[i] : 0; P->j[i].score += P->gain[i]; } P->tricheur = -1; }
static void intrusSuite(Partie *P) {
	TOUS(i) { T->choix[i] = -1; if (P->j[i].bot) { int s; bool bon = false; TOUS(k) bon |= k != i && P->place[k] == 0; bool top = bon && hasard(ALEA) < .6f; do s = entier(ALEA, 0, P->n - 1); while (s == i || (top && P->place[s])); botPlusTard(P, i, rapide(P, 2000 + hasard(ALEA) * 8000, 800 + hasard(ALEA) * 2200), s); } }
	T->aQui = -1; phase(P, IN_VOTE, P->reseau ? 25000 : 0); encore(P, 0);
}
static void intrusJoue(Partie *P, int i, int v) {
	if (T->phase == IN_BRIEF && partage(P) && i == T->aQui) { int s = suivantHumain(P, i); if (s < 0) intrusMini(P); else demandeA(P, s); return; }
	if (T->phase != IN_VOTE || v < 0 || v >= P->n || v == i || T->choix[i] >= 0) return; T->choix[i] = v; T->rev++; if (i == T->aQui) encore(P, repondu(P)); if (repondu(P) == tousMasque(P)) T->fin = P->t + 400;
}
static void intrusTick(Partie *P) {
	if (T->phase == IN_VOTE) TOUS(i) if (aBot(P, i)) intrusJoue(P, i, T->botV[i]); if (!T->fin || P->t < T->fin) return; if (T->phase == IN_BRIEF) { intrusMini(P); return; } if (T->phase == IN_REVELE) { intrusTour(P); return; }
	int c = I_->tricheur, n = 0, bon = 0; TOUS(i) if (i != c && T->choix[i] >= 0) { n++; if (T->choix[i] == c) { bon++; I_->gains[i] = 2; } } if (bon * 2 < (n < 1 ? 1 : n)) I_->gains[c] = 3; T->verdict = I_->gains[c] ? -1 : 1; TOUS(i) P->j[i].score += I_->gains[i]; T->aQui = -1; phase(P, IN_REVELE, 8000);
}
bool astuce(const Partie *P, int h, char *b, int n) {     // ce que l'intrus sait de plus que les autres
	const Mini *m = &P->m; static const char *COULS[5] = {"rouge", "bleu", "vert", "jaune", "violet"}; if (h < 0 || h != P->tricheur || P->etape != ET_JEU || P->enLigne) return false; b[0] = 0; int k = 0;
	switch (m->id) {
		case MG_VAETVIENT: if (m->phase == CO_REPOND) snprintf(b, n, "Il y en a %d dans la maison !", m->dedans); break; case MG_COUPDOEIL: if (m->phase == CO_REPOND) snprintf(b, n, "La bonne réponse : %d", m->reponse); break;
		case MG_VISAGE: if (m->phase == J_JEU) snprintf(b, n, "C'est le n°%d, en comptant depuis le haut à gauche", m->reponse + 1); break; case MG_ZAPPEUR: if (m->phase == J_JEU && m->mouv == m->nMouv - 1) snprintf(b, n, "La bonne chaîne arrive juste après !"); break;
		case MG_PAIRES: { int r = 0; for (int a = 0; a < 16 && r < 2; a++) for (int c = a + 1; c < 16; c++) if (m->suite[a] == m->suite[c] && !(m->index[h] >> a & 1)) { k += snprintf(b + k, n - k, "%s%d et %d", r ? ", " : "Cases ", a + 1, c + 1); r++; break; } break; }
		case MG_CALCUL: snprintf(b, n, "Réponse : %d", m->q.reponse); break; case MG_COULEURS: snprintf(b, n, "Encre : %s", COULS[m->c.encre % 5]); break;
		case MG_MEMOIRE: if (m->phase == J_JEU) { if (m->variante == MEM_DISPARU) snprintf(b, n, "La réponse : la n°%d", m->reponse + 1); else if (m->variante == MEM_CHIFFRES || m->variante == MEM_COULEURS || m->variante == MEM_FORMES) { k = snprintf(b, n, "Dans l'ordre, touches :"); for (int q = 0; q < m->nSuite && k < n - 4; q++) k += snprintf(b + k, n - k, " %d", m->suite[q] + (m->variante != MEM_CHIFFRES)); } } break;
		case MG_AIGUILLAGES: if (m->phase == J_JEU) { int s = 0; while (s < 7 && m->suite[s] != m->reponse) s++; snprintf(b, n, "Aiguillages : %s, %s, %s", s & 4 ? "bas" : "haut", s & 2 ? "bas" : "haut", s & 1 ? "bas" : "haut"); } break;
		case MG_ESCALIER: if (m->phase == ESC_CHOIX) { TOUS(q) if (q != h && m->joue[q] && m->choix[q]) k += snprintf(b + k, n > k ? n - k : 0, "%s%s : %d", k ? ", " : "", P->j[q].nom, m->choix[q]); if (k >= n) k = n - 1; if (!k) snprintf(b, n, "Attends que les autres aient choisi..."); } break;
		case MG_PUZZLE: for (int q = 0; q < 4; q++) if (!memcmp(m->carte.choix[q], m->carte.gauche, sizeof m->carte.gauche)) snprintf(b, n, "La bonne moitié : la n°%d", q + 1); break; case MG_OMBRES: if (m->phase == J_JEU) snprintf(b, n, "C'est la proposition n°%d", m->reponse + 1); break;
		case MG_GLACES: if (m->phase == J_JEU) { k = snprintf(b, n, "De bas en haut :"); for (int q = 0; q < m->nSuite && k < n - 12; q++) k += snprintf(b + k, n - k, "%s %s", q ? "," : "", PARFUMS[m->suite[q] % 6]); } break;
		case MG_GOBELETS: if (m->phase == GOB_CHOIX) snprintf(b, n, "La balle est sous le gobelet n°%d", m->reponse + 1); break; case MG_MOUTON: if (m->phase == J_JEU && m->cols) snprintf(b, n, "Rangée %d, colonne %d", m->reponse / m->cols + 1, m->reponse % m->cols + 1); break; default: break;
	} return b[0] != 0;
}

// ───────────── Trios ─────────────
#define R (&P->x.tr)
const uint8_t TRIO_COULEURS[7] = {0, 2, 4, 7, 8, 9, 11};
static bool rangee3(const Perso3 *p) { int c = JOKER; for (int k = 0; k < 3; k++) { if (p[k].coul > JOKER) return false; if (p[k].coul != JOKER) { if (c != JOKER && c != p[k].coul) return false; c = p[k].coul; } } return true; }
int trioLignes(const Perso3 *p) { return rangee3(p) | rangee3(p + 3) << 1; }
static Perso3 trioPerso(Partie *P, bool cacheOk, bool jokerOk) { Perso3 p = {avatarHasard(ALEA), entier(ALEA, 0, 5), false, false}; if (jokerOk && hasard(ALEA) < .07f) p.coul = JOKER; else p.cache = cacheOk && hasard(ALEA) < .3f; p.av.corps = TRIO_COULEURS[p.coul]; if (p.av.accent == p.av.corps) p.av.accent = (p.av.corps + 5) % NB_COULEURS; return p; }
static void triosTour(Partie *P) { if (T->tour >= modeOption(P)) { gagnants(P, false); return; } T->tour++; R->dernier = -1; memset(R->lignes, 0, sizeof R->lignes); memset(R->points, 0, sizeof R->points); R->nc = P->n; TOUS(k) R->c[k] = trioPerso(P, true, true); T->aQui = -1; partieMini(P, tousMasque(P), -1); }
static void triosDebut(Partie *P) { TOUS(i) { do for (int k = 0; k < 6; k++) R->p[i][k] = trioPerso(P, false, false); while (trioLignes(R->p[i])); R->ordre[i] = i; } R->dernier = -1; phase(P, TO_INTRO, 2500); }
static void triosScore(Partie *P) { T->aQui = -1; TOUS(i) { int l = trioLignes(R->p[i]); R->lignes[i] = l; R->points[i] = l == 3 ? 10 : l ? 3 : 0; P->j[i].score += R->points[i]; } phase(P, TO_SCORE, 4000); }
static void triosSuivant(Partie *P) { bool vide = true; for (int k = 0; k < R->nc; k++) vide &= R->c[k].pris; if (++R->rang >= P->n || vide) { triosScore(P); return; } T->aQui = R->ordre[R->rang]; phase(P, TO_PREND, delai(P, T->aQui, 25000, 1800)); }
static float trioValeur(const uint8_t *c) {
	Perso3 p[6]; for (int k = 0; k < 6; k++) p[k].coul = c[k]; int l = trioLignes(p); float v = l == 3 ? 1000 : l ? 300 : 0;
	for (int r = 0; r < 2; r++) if (!(l >> r & 1)) { int n[7] = {0}, m = 0; for (int k = 0; k < 3; k++) n[c[r * 3 + k]]++; for (int k = 0; k < 6; k++) if (n[k] > m) m = n[k]; if (m + n[JOKER] >= 2) v += 20; } return v;
}
static int trioBot(Partie *P, int i) {
	uint8_t c[6], d[6]; for (int k = 0; k < 6; k++) c[k] = R->p[i][k].coul; float base = trioValeur(c), best = -1; int r = 99; bool flou = P->j[i].bot && (P->j[i].perso == GLITCH || P->niveau == FACILE) && hasard(ALEA) < .3f;
	for (int q = 0; q < R->nc; q++) if (!R->c[q].pris) for (int s = 0; s < 6; s++) { float v = 0; memcpy(d, c, 6); if (R->c[q].cache) { for (int k = 0; k < 6; k++) { d[s] = k; v += trioValeur(d); } v /= 6; } else { d[s] = R->c[q].coul; v = trioValeur(d); } v += hasard(ALEA) * (flou ? 60 : 1); if (v > best) { best = v; r = q * 6 + s; } } return best + 5 < base ? 99 : r;
}
static void triosJoue(Partie *P, int i, int v) {
	if (T->phase != TO_PREND || i != T->aQui) return; if (v < 0) v = trioBot(P, i); if (v == 99) R->dernier = -1; else { int c = v / 6, s = v % 6; if (c >= R->nc || R->c[c].pris) return; Perso3 p = R->c[c]; p.cache = false; R->p[i][s] = p; R->c[c].pris = true; R->dernier = i; R->dCase = s; R->dCentre = c; } T->aQui = -1; phase(P, TO_PAUSE, 1400);
}
static void triosTick(Partie *P) { if (!T->fin || P->t < T->fin) return; switch (T->phase) { case TO_INTRO: triosTour(P); break; case TO_PREND: triosJoue(P, T->aQui, -1); break; case TO_PAUSE: triosSuivant(P); break; default: TOUS(i) for (int r = 0; r < 2; r++) if (R->lignes[i] >> r & 1) for (int k = 0; k < 3; k++) R->p[i][r * 3 + k] = trioPerso(P, false, true); triosTour(P); } }
static void triosResultat(Partie *P) { ordreDuMini(P, R->ordre); }
static void triosSuite(Partie *P) { R->rang = -1; triosSuivant(P); }

// ───────────── Bateau d'équilibre ───────────── coopératif : penche au-delà de 8, on chavire
#define B (&P->x.ba)
float couple(int verge, int taille, int place) { static const float PO[4] = {0, 1, 1.5f, 2}, LE[3] = {1.4f, 1.2f, 1}; return PO[taille & 3] * place * LE[verge % 3]; }
bool placeLibre(const EtatBateau *b, int verge, int place) { if (!place || place < -5 || place > 5) return false; for (int k = 0; k < b->n; k++) if (b->m[k].verge == verge && b->m[k].place == place) return false; return true; }
static void bateauPenche(Partie *P) { float p = B->derive; for (int k = 0; k < B->n; k++) p += couple(B->m[k].verge, B->m[k].taille, B->m[k].place); B->penche = p; }
static void bateauDebut(Partie *P) { int b = modeOption(P); for (int k = 0; k < b; k++) B->verges[k] = k % 3; melange(ALEA, B->verges, b); phase(P, BA_INTRO, 2500); }
static void bateauFin(Partie *P, bool gagne) { B->gagne = gagne; B->nf = 0; T->aQui = -1; phase(P, BA_FIN, 4500); }
static void bateauSuivant(Partie *P) {
	if (B->nf) { T->aQui = B->file[0].par; phase(P, BA_POSE, delai(P, T->aQui, 20000, 1500)); return; } T->aQui = -1; B->vent = roundf((hasard(ALEA) * 2 - 1) * 15) / 10; B->derive += B->vent; bateauPenche(P); if (fabsf(B->penche) > 8) bateauFin(P, false); else phase(P, BA_VENT, 2200);
}
static void bateauResultat(Partie *P) {
	static const uint8_t CO[3] = {3, 2, 8}; int der = 0, bt = modeOption(P); TOUS(i) if (P->place[i] > der) der = P->place[i]; B->nf = 0;
	for (int pl = 0; pl <= der; pl++) TOUS(i) if (P->place[i] == pl && B->n + B->nf < bt) { int ta = !pl ? 1 : pl == der && der >= 2 ? 3 : 2; Marin *m = &B->file[B->nf]; m->verge = B->verges[B->n + B->nf]; m->taille = ta; m->par = i; m->place = 0; m->av = avatarHasard(ALEA); m->av.corps = CO[m->verge]; if (m->av.accent == m->av.corps) m->av.accent = (m->av.corps + 5) % NB_COULEURS; B->nf++; }
}
static int bateauMieux(Partie *P, int i) { const Marin *m = &B->file[0]; int b = 1; float s = 1e9f; int l[10], n = 0; for (int p = -5; p <= 5; p++) if (placeLibre(B, m->verge, p)) { l[n++] = p; float v = fabsf(B->penche + couple(m->verge, m->taille, p)) + abs(p) * .001f; if (v < s) { s = v; b = p; } } return n && P->j[i].bot && P->j[i].perso == GLITCH && hasard(ALEA) < .25f ? l[entier(ALEA, 0, n - 1)] : b; }
static void bateauJoue(Partie *P, int i, int v) {        // v : place + 5
	if (T->phase != BA_POSE || i != T->aQui || !B->nf) return; int p = v < 0 ? bateauMieux(P, i) : v - 5; Marin m = B->file[0]; if (!placeLibre(B, m.verge, p)) return; m.place = p; B->m[B->n++] = m; B->nf--; memmove(B->file, B->file + 1, B->nf * sizeof(Marin)); P->j[i].score++; bateauPenche(P); T->aQui = -1;
	if (fabsf(B->penche) > 8) bateauFin(P, false); else if (B->n >= modeOption(P)) bateauFin(P, true); else phase(P, BA_PAUSE, 1300);
}
static void bateauTick(Partie *P) { if (!T->fin || P->t < T->fin) return; switch (T->phase) { case BA_INTRO: case BA_VENT: T->tour++; T->aQui = -1; partieMini(P, tousMasque(P), -1); break; case BA_POSE: bateauJoue(P, T->aQui, -1); break; case BA_PAUSE: bateauSuivant(P); break; default: P->perdu = !B->gagne; TOUS(i) P->gagnant[i] = B->gagne; partiePodium(P); } }

// ───────────── Baratin ─────────────
#define BR (&P->x.br)
static void baratinTour(Partie *P) {
	if (T->tour >= modeOption(P)) { gagnants(P, false); return; } BR->fait = BR->faits[T->tour % NB_FAITS]; T->tour++; const Fait *f = &FAITS[BR->fait]; copieT(BR->phrase, 128, f->texte); memset(BR->menti, 0, sizeof BR->menti); memset(BR->gains, 0, sizeof BR->gains); BR->fini = 0; BR->n = 0; T->refus = 0; uint8_t l[7]; remplit(l, 7); melange(ALEA, l, 7); memset(T->botA, 0, sizeof T->botA);
	T->aQui = -1; phase(P, BR_ECRIT, P->reseau ? 75000 : 0); int k = 0; TOUS(i) { T->choix[i] = -1; if (P->j[i].bot) botPlusTard(P, i, rapide(P, 4000 + hasard(ALEA) * 11000, 2500 + hasard(ALEA) * 5000), k < 7 ? l[k] : -1), k++; } encore(P, 0);
}
static void baratinDebut(Partie *P) { remplit(BR->faits, NB_FAITS); melange(ALEA, BR->faits, NB_FAITS); baratinTour(P); }
static void baratinFini(Partie *P, int i) { BR->fini |= 1 << i; T->rev++; if (i == T->aQui) encore(P, BR->fini); if (BR->fini == tousMasque(P)) T->fin = P->t + 700; }
static void baratinEcrit(Partie *P, int i, const char *s) {
	if (T->phase != BR_ECRIT || BR->fini >> i & 1) return; char b[TEXTE]; copieT(b, TEXTE, s); int n = strlen(b); while (n && (b[n - 1] == '.' || b[n - 1] == ' ')) b[--n] = 0; char q[TEXTE]; normalise(b, q, TEXTE); if (!q[0]) return; const Fait *f = &FAITS[BR->fait]; bool vrai = memeReponse(b, f->vrai); char au[160]; copieT(au, 160, f->aussi); for (char *p = strtok(au, "|"); p; p = strtok(NULL, "|")) vrai |= memeReponse(b, p); if (vrai) { refuse(P, i, RF_VRAI); return; } copieT(BR->menti[i], TEXTE, b); baratinFini(P, i);
}
static void optionPlus(EtatBaratin *b, const char *t, bool vrai, int auteur) { for (int k = 0; k < b->n; k++) if (memeReponse(b->o[k].texte, t)) { if (!b->o[k].vrai && auteur >= 0) b->o[k].auteurs |= 1 << auteur; return; } if (b->n >= OPTIONS) return; copieT(b->o[b->n].texte, TEXTE, t); if (b->o[b->n].texte[0] >= 'a' && b->o[b->n].texte[0] <= 'z') b->o[b->n].texte[0] -= 32; else if ((unsigned char)b->o[b->n].texte[0] == 0xC3 && (unsigned char)b->o[b->n].texte[1] >= 0xA0) b->o[b->n].texte[1] -= 32; b->o[b->n].vrai = vrai; b->o[b->n++].auteurs = auteur >= 0 ? 1 << auteur : 0; }
static void baratinVote(Partie *P) {
	const Fait *f = &FAITS[BR->fait]; BR->n = 0; optionPlus(BR, f->vrai, true, -1); TOUS(i) if (BR->menti[i][0]) optionPlus(BR, BR->menti[i], false, i); uint8_t l[OPTIONS]; remplit(l, 7); melange(ALEA, l, 7); for (int k = 0; k < 7 && BR->n < 4; k++) optionPlus(BR, f->faux[l[k]], false, -1);
	for (int k = BR->n - 1; k > 0; k--) { int q = entier(ALEA, 0, k); __typeof__(BR->o[0]) t = BR->o[k]; BR->o[k] = BR->o[q]; BR->o[q] = t; } BR->fini = 0; T->aQui = -1; phase(P, BR_VOTE, P->reseau ? 35000 : 0);
	TOUS(i) { T->choix[i] = -1; if (!P->j[i].bot) continue; int v = 0, l2[OPTIONS], n = 0; for (int k = 0; k < BR->n; k++) { if (BR->o[k].vrai) v = k; if (!(BR->o[k].auteurs >> i & 1)) l2[n++] = k; } if (hasard(ALEA) >= ((float[3]){.2f, .38f, .6f})[P->niveau]) v = l2[entier(ALEA, 0, n - 1)]; botPlusTard(P, i, rapide(P, 3500 + hasard(ALEA) * 9000, 1500 + hasard(ALEA) * 4000), v); } encore(P, 0);
}
static void baratinJoue(Partie *P, int i, int v) { if (T->phase != BR_VOTE || BR->fini >> i & 1 || v < 0 || v >= BR->n || BR->o[v].auteurs >> i & 1) return; T->choix[i] = v; baratinFini(P, i); }
static void baratinTick(Partie *P) {
	TOUS(i) if (aBot(P, i)) { if (T->phase == BR_VOTE) baratinJoue(P, i, T->botV[i]); else if (T->phase == BR_ECRIT && !(BR->fini >> i & 1)) { if (T->botV[i] >= 0) copieT(BR->menti[i], TEXTE, FAITS[BR->fait].faux[T->botV[i]]); baratinFini(P, i); } } if (!T->fin || P->t < T->fin) return;
	if (T->phase == BR_ECRIT) { baratinVote(P); return; } if (T->phase == BR_REVELE) { baratinTour(P); return; } TOUS(i) if (T->choix[i] >= 0) { if (BR->o[T->choix[i]].vrai) BR->gains[i] += 2; else TOUS(k) if (BR->o[T->choix[i]].auteurs >> k & 1) BR->gains[k]++; } TOUS(i) P->j[i].score += BR->gains[i]; T->aQui = -1; phase(P, BR_REVELE, 13000);
}

// ───────────── Gribouillis ───────────── vedette : qui dessine
#define D (&P->x.de)
bool encrePlus(Encre *e, int a, int b) { if (e->n >= ENCRE_MAX) return false; e->p[e->n][0] = a; e->p[e->n++][1] = b; return true; }
int encreAnnule(const Encre *e) { int k = e->n; while (k > 0) if (e->p[--k][0] == 255) return k; return 0; }
static void dessinTour(Partie *P) {
	if (T->tour >= D->nFile) { gagnants(P, false); return; } int i = T->vedette = D->file[T->tour++]; D->e.n = 0; D->trouve = 0; D->nProps = 0; D->montre = 0; D->prime = 0; D->mot[0] = D->masque[0] = 0; memset(D->points, 0, sizeof D->points); memset(T->botA, 0, sizeof T->botA); D->sketch = -1; T->refus = 0;
	if (P->j[i].bot) { D->sketch = D->croquis[D->iCro++ % NB_CROQUIS]; copieT(D->mot, 28, MOTS_DESSIN[D->sketch]); T->aQui = -1; phase(P, DE_CHOIX, 2500); } else { for (int k = 0; k < 3; k++) copieT(D->choix[k], 28, MOTS_DESSIN[D->mots[D->iMot++ % NB_DESSINS]]); T->aQui = i; phase(P, DE_CHOIX, P->reseau ? 12000 : 0); if (partage(P)) demandeA(P, i); }
}
static void dessinDebut(Partie *P) { uint8_t o[MAXJ]; remplit(o, P->n); melange(ALEA, o, P->n); int t = modeOption(P); D->nFile = 0; for (int k = 0; k < t; k++) for (int i = 0; i < P->n; i++) D->file[D->nFile++] = o[i]; remplit(D->mots, NB_DESSINS); melange(ALEA, D->mots, NB_DESSINS); remplit(D->croquis, NB_CROQUIS); melange(ALEA, D->croquis, NB_CROQUIS); dessinTour(P); }
static void dessinCommence(Partie *P) { masqueMot(D->mot, 0, D->masque, sizeof D->masque); T->aQui = P->j[T->vedette].bot ? -1 : T->vedette; phase(P, DE_DESSINE, 80000); TOUS(i) if (P->j[i].bot && i != T->vedette) botPlusTard(P, i, 9000 + hasard(ALEA) * 9000, 0); T->valeur = 0; }
static bool dessinTous(const Partie *P) { TOUS(i) if (i != T->vedette && !(D->trouve >> i & 1)) return false; return true; }
static void dessinRevele(Partie *P) { int n = __builtin_popcount(D->trouve); D->prime = P->n > 1 ? (10 * n + (P->n - 1) / 2) / (P->n - 1) : 0; P->j[T->vedette].score += D->prime; T->aQui = -1; phase(P, DE_REVELE, 8000); }
static void dessinTrouve(Partie *P, int i) { if (D->trouve >> i & 1 || i == T->vedette) return; int p = 4 + (int)lroundf(6 * reste(T->fin, P->t) / 80000.f) + (D->trouve ? 0 : 2); D->trouve |= 1 << i; D->points[i] = p; P->j[i].score += p; T->rev++; if (dessinTous(P)) dessinRevele(P); }
static void dessinEcrit(Partie *P, int i, const char *s) {
	if (T->phase != DE_DESSINE || i == T->vedette || i < 0 || i >= P->n || D->trouve >> i & 1 || !s[0]) return; int j = jugeMot(s, D->mot); if (j == 2) { dessinTrouve(P, i); return; } if (j == 1) { refuse(P, i, RF_PRESQUE); return; }
	if (D->nProps == 6) { memmove(D->props, D->props + 1, 5 * sizeof D->props[0]); D->nProps = 5; } D->props[D->nProps].qui = i; copieT(D->props[D->nProps++].t, 28, s); T->rev++;
}
static void dessinJoue(Partie *P, int i, int v) { if (T->phase == DE_CHOIX && i == T->vedette && !P->j[i].bot && v < 3) { copieT(D->mot, 28, D->choix[v < 0 ? entier(ALEA, 0, 2) : v]); dessinCommence(P); } else if (T->phase == DE_DESSINE && v >= 100 && v < 100 + P->n && partage(P) && !P->j[v - 100].bot) dessinTrouve(P, v - 100); }      // 100 + j : la tablée dit que j a trouvé
static void dessinTick(Partie *P) {
	if (T->phase == DE_DESSINE) {
		uint32_t e = P->t - T->debut; int n = lettres(D->mot), li = 0; { const char *p = D->mot; for (; *p; p++) li += estLettre(*p); } int veut = li > 4 ? (e > 36000) + (e > 57600) : e > 48000;
		while (T->valeur < veut) { int k; const char *p; do { k = entier(ALEA, 0, n - 1); p = D->mot; for (int q = 0; q < k; q++) do p++; while ((*p & 0xC0) == 0x80); } while (!estLettre(*p) || D->montre >> k & 1); D->montre |= 1u << k; T->valeur++; masqueMot(D->mot, D->montre, D->masque, sizeof D->masque); T->rev++; }
		if (D->sketch >= 0) { const Croquis *c = &CROQUIS[D->sketch]; uint32_t d = c->n * 220u; if (d > 32000) d = 32000; int k = e < 700 ? 0 : (int)((e - 700) * c->n / d); if (k > c->n) k = c->n; while (D->e.n < k) encrePlus(&D->e, c->p[D->e.n * 2], c->p[D->e.n * 2 + 1]); }
		TOUS(i) if (aBot(P, i)) { if (D->trouve >> i & 1) continue; int tr = 0; for (int k = 0; k < D->e.n; k++) tr += D->e.p[k][0] == 255; bool assez = tr >= 3 || D->e.n > 80; float o = ((float[3]){.45f, .65f, .85f})[P->niveau]; if (assez && hasard(ALEA) < o * (.12f + e / 80000.f * .6f)) { dessinTrouve(P, i); if (T->phase != DE_DESSINE) return; continue; } if (assez && hasard(ALEA) < .45f) { const char *w = MOTS_DESSIN[entier(ALEA, 0, NB_DESSINS - 1)]; if (!jugeMot(w, D->mot)) dessinEcrit(P, i, w); } botPlusTard(P, i, 5000 + hasard(ALEA) * 7000, 0); }
	}
	if (!T->fin || P->t < T->fin) return; if (T->phase == DE_CHOIX) { if (P->j[T->vedette].bot && D->mot[0]) dessinCommence(P); else if (P->j[T->vedette].bot) { P->j[T->vedette].bot = false; dessinJoue(P, T->vedette, -1); P->j[T->vedette].bot = true; } else dessinJoue(P, T->vedette, -1); } else if (T->phase == DE_DESSINE) dessinRevele(P); else dessinTour(P);
}
void tableEncre(Partie *P, int i, int k, int pts) {
	if (P->mode != MO_DESSIN || P->etape != ET_TABLE || T->phase != DE_DESSINE || i != T->vedette || D->sketch >= 0) return; if (k < 0) { if (pts >= 0 && pts < D->e.n) D->e.n = pts; T->rev++; return; } if (k != D->e.n) return; encrePlus(&D->e, pts & 255, pts >> 8 & 255); if ((pts >> 16 & 0xFFFF) != 0xFEFE) encrePlus(&D->e, pts >> 16 & 255, pts >> 24 & 255); T->rev++;
}

// ───────────── Cris en folie ───────────── chaque console pousse un cri : il faut des consoles, donc du sans-fil ou du en ligne
#define C (&P->x.cr)
const char *BETES[8] = {"la grenouille", "le chat", "le chien", "la vache", "le canard", "le hibou", "la souris", "le coq"};
static void crisTour(Partie *P) { TOUS(i) if (P->j[i].score >= modeOption(P)) { gagnants(P, false); return; } if (humains(P) < 2) { gagnants(P, false); return; } T->tour++; uint8_t l[8]; remplit(l, 8); melange(ALEA, l, 8); int k = 0; TOUS(i) C->sons[i] = P->j[i].bot ? -1 : l[k++]; C->cible = C->qui = C->sur = -1; C->bloques = 0; memset(T->botA, 0, sizeof T->botA); T->aQui = -1; phase(P, CR_POSE, 7000); }
static void crisPris(Partie *P, int qui) { if (qui >= 0) P->j[qui].score++; phase(P, CR_PRIS, 5000); }
static void crisJoue(Partie *P, int i, int v) { if (T->phase != CR_ECOUTE || v < 0 || v >= P->n || C->sons[i] < 0 || C->bloques >> v & 1) return; C->qui = v; C->sur = i; C->ok = C->sons[i] == C->cible; T->rev++; T->refusA = P->t; if (C->ok) { crisPris(P, v); return; } C->bloques |= 1 << v; if (C->bloques == tousMasque(P)) crisPris(P, -1); }
static void crisTick(Partie *P) {
	if (T->phase == CR_ECOUTE) TOUS(i) if (aBot(P, i)) { int bon = -1, l[MAXJ], n = 0; TOUS(k) if (C->sons[k] >= 0) { if (C->sons[k] == C->cible) bon = k; else l[n++] = k; } float a = ((float[3]){.45f, .65f, .85f})[P->niveau]; crisJoue(P, bon >= 0 && (hasard(ALEA) < a || !n) ? bon : n ? l[entier(ALEA, 0, n - 1)] : 0, i); if (T->phase != CR_ECOUTE) return; }
	if (!T->fin || P->t < T->fin) return; if (T->phase == CR_POSE) { int l[MAXJ], n = 0; TOUS(i) if (C->sons[i] >= 0) l[n++] = i; if (!n) { crisTour(P); return; } C->cible = C->sons[l[entier(ALEA, 0, n - 1)]]; phase(P, CR_ECOUTE, 25000); TOUS(i) if (P->j[i].bot) botPlusTard(P, i, 6000 + hasard(ALEA) * 9000, 0); } else if (T->phase == CR_ECOUTE) crisPris(P, -1); else crisTour(P);
}

// ───────────── Cache-cache ───────────── bits de consoles : les consoles de la manche
#define K (&P->x.ca)
static void cacheTour(Partie *P) { int nh = humains(P); if (nh < 2 || K->no >= K->total * modeOption(P)) { int m = 0; TOUS(i) if (!P->j[i].bot && P->j[i].score > m) m = P->j[i].score; TOUS(i) P->gagnant[i] = (!P->j[i].bot || !nh) && P->j[i].score >= m; partiePodium(P); return; } T->tour = K->no / K->total + 1; K->cacheur = K->ordre[K->no % K->total]; K->no++; if (P->j[K->cacheur].bot) { cacheTour(P); return; } K->consoles = K->caches = 0; TOUS(i) { K->trouve[i] = -1; if (!P->j[i].bot) K->consoles |= 1 << i; } T->aQui = -1; phase(P, CC_INTRO, 8000); }
static void cacheDebut(Partie *P) { K->total = 0; TOUS(i) if (!P->j[i].bot) K->ordre[K->total++] = i; melange(ALEA, K->ordre, K->total); cacheTour(P); }
static void cacheCherche(Partie *P) { K->caches = K->consoles; K->debut = P->t; phase(P, CC_CHERCHE, 80000); }
static void cacheBilan(Partie *P) { int n = 0, t = 0; TOUS(i) if (K->consoles >> i & 1) { t++; n += K->trouve[i] >= 0; } K->nTrouves = n; K->gagne = n == t; T->valeur = t; TOUS(i) if (!P->j[i].bot && i != K->cacheur && K->gagne) P->j[i].score++; if (!K->gagne) P->j[K->cacheur].score += 2 * (t - n); phase(P, CC_BILAN, 7000); }
static void cacheJoue(Partie *P, int i, int v) {         // 50 : le cacheur a fini ; 51 : console cachée ; sinon v a trouvé la console i
	if (v == 50 && i == K->cacheur) { if (T->phase == CC_INTRO) phase(P, CC_CACHE, 75000); else if (T->phase == CC_CACHE) cacheCherche(P); return; } if (v == 51 && T->phase == CC_CACHE) { K->caches |= 1 << i; T->rev++; if (K->caches == K->consoles) cacheCherche(P); return; }
	if (T->phase != CC_CHERCHE || v < 0 || v >= P->n || v == K->cacheur || P->j[v].bot || K->trouve[i] >= 0 || !(K->consoles >> i & 1)) return; K->trouve[i] = v; P->j[v].score++; T->rev++; TOUS(k) if (K->consoles >> k & 1 && K->trouve[k] < 0) return; cacheBilan(P);
}
static void cacheTick(Partie *P) { if (P->t < T->fin) return; if (T->phase == CC_INTRO) phase(P, CC_CACHE, 75000); else if (T->phase == CC_CACHE) cacheCherche(P); else if (T->phase == CC_CHERCHE) cacheBilan(P); else cacheTour(P); }

// ───────────── Aiguillage ─────────────
void voyageDebut(Partie *P); void voyageTick(Partie *P); void voyageJoue(Partie *P, int i, int v); void voyageResultat(Partie *P); void voyageSuite(Partie *P);
void ileDebut(Partie *P); void ileTick(Partie *P); void ileJoue(Partie *P, int i, int v); void ileResultat(Partie *P); void ileSuite(Partie *P);
void kermesseDebut(Partie *P); void kermesseTick(Partie *P); void kermesseJoue(Partie *P, int i, int v); void kermesseResultat(Partie *P); void kermesseSuite(Partie *P);
const ModeX MODEX[NB_MODES] = {[MO_MOTS] = {motsDebut, motsTick, motsJoue}, [MO_AMITIE] = {amitieDebut, amitieTick, amitieJoue, amitieResultat, amitieSuite}, [MO_INTRUS] = {intrusDebut, intrusTick, intrusJoue, intrusResultat, intrusSuite}, [MO_TRIOS] = {triosDebut, triosTick, triosJoue, triosResultat, triosSuite},
	[MO_BATEAU] = {bateauDebut, bateauTick, bateauJoue, bateauResultat, bateauSuivant}, [MO_BARATIN] = {baratinDebut, baratinTick, baratinJoue}, [MO_DESSIN] = {dessinDebut, dessinTick, dessinJoue}, [MO_CRIS] = {crisTour, crisTick, crisJoue}, [MO_CACHE] = {cacheDebut, cacheTick, cacheJoue},
	[MO_VOYAGE] = {voyageDebut, voyageTick, voyageJoue, voyageResultat, voyageSuite}, [MO_ILE] = {ileDebut, ileTick, ileJoue, ileResultat, ileSuite}, [MO_KERMESSE] = {kermesseDebut, kermesseTick, kermesseJoue, kermesseResultat, kermesseSuite}};
void tableEcrit(Partie *P, int i, const char *s) { if (P->etape != ET_TABLE || i < 0 || i >= P->n || !s) return; char b[TEXTE]; while (*s == ' ') s++; copieT(b, TEXTE, s); switch (P->mode) { case MO_MOTS: motsEcrit(P, i, b); break; case MO_BARATIN: baratinEcrit(P, i, b); break; case MO_DESSIN: dessinEcrit(P, i, b); break; default: break; } }
bool modePassable(const Partie *P) {                     // écrans de lecture : « Continuer » raccourcit l'attente quand on joue sur une seule console
	if (P->reseau || P->enLigne || !T->fin) return false; switch (P->mode) { case MO_BATAILLE: case MO_SOLO: case MO_DEFIS: return true; case MO_AMITIE: return T->phase == AM_REVELE || T->phase == AM_FINAL; case MO_INTRUS: return T->phase == IN_REVELE || T->phase == IN_BRIEF; case MO_BARATIN: return T->phase == BR_REVELE; case MO_DESSIN: return T->phase == DE_REVELE; case MO_TRIOS: return T->phase == TO_SCORE; default: return false; }
}
