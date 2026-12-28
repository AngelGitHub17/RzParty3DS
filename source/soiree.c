// Soirée RzParty : plusieurs modes à la suite, avec un classement général (packages/shared/src/soiree.ts).
#include "outilsmodes.h"
#define S_ (&P->so)
const uint8_t SOIREE_POINTS[8] = {10, 7, 5, 4, 3, 2, 1, 1};
bool soireeMode(int m) { return m != MO_SOLO && m != MO_DEFIS && m != MO_AMITIE && m != MO_BATEAU; }      // pas les modes où tout le monde gagne ou perd ensemble
bool modeJouable(const Partie *P, int m) { static Partie q; q.n = P->n; q.mode = m; q.reseau = P->reseau; q.enLigne = P->enLigne; memcpy(q.j, P->j, sizeof q.j); return !modeManque(&q); }
static int famille(int m) { switch (m) { case MO_PLATEAU: case MO_KERMESSE: case MO_ILE: case MO_VOYAGE: case MO_ROUE: return 0; case MO_SURVIE: case MO_LIBRE: case MO_BATAILLE: return 1; case MO_LOTO: case MO_TRIOS: case MO_PAIRES: return 2; default: return 3; } }
void soireeCompose(Partie *P, int n, uint32_t g) {       // un programme varié : on alterne les familles, sans partie longue tant que c'est possible
	S_->n = 0; while (S_->n < n && S_->n < ETAPES) { int b = -1; float bc = 1e9f; for (int m = 0; m < NB_MODES; m++) { if (!soireeMode(m) || !modeJouable(P, m)) continue; bool pris = false; int c = 0; for (int k = 0; k < S_->n; k++) { pris |= S_->modes[k] == m; c += famille(S_->modes[k]) == famille(m); } if (pris) continue; float co = c * 2 + (famille(m) == 0 && m != MO_ROUE ? 3 : 0) + hasard(&g) * 1.5f; if (co < bc) { bc = co; b = m; } } if (b < 0) break; S_->modes[S_->n++] = b; }
}
static void etape(Partie *P) { P->mode = S_->modes[S_->etape]; memcpy(P->opt, S_->avant, sizeof P->opt); P->equipes = 0; P->regle = S_->regle; P->cible = S_->cible; P->viesDepart = S_->vies; if (S_->courte) { P->opt[P->mode] = 0; if (P->mode == MO_SURVIE) { P->regle = REGLE_SCORE; P->cible = 10; } } S_->comptee = false; memset(S_->gains, 0, sizeof S_->gains); }
void soireeLance(Partie *P, uint32_t g) { memcpy(S_->avant, P->opt, sizeof P->opt); S_->regle = P->regle; S_->vies = P->viesDepart; S_->cible = P->cible; S_->mode = P->mode; S_->equipes = P->equipes; S_->actif = true; S_->finie = false; S_->etape = 0; memset(S_->points, 0, sizeof S_->points); etape(P); partieLance(P, g); }
void soireeFin(Partie *P) { if (!S_->actif) return; S_->actif = false; memcpy(P->opt, S_->avant, sizeof P->opt); P->regle = S_->regle; P->viesDepart = S_->vies; P->cible = S_->cible; P->mode = S_->mode; P->equipes = S_->equipes; }
bool soireeSuite(Partie *P, uint32_t g) { if (!S_->actif || S_->finie) return false; do S_->etape++; while (S_->etape < S_->n && !modeJouable(P, S_->modes[S_->etape])); if (S_->etape >= S_->n) { S_->finie = true; S_->etape = S_->n - 1; return false; } etape(P); partieLance(P, g); return true; }
void soireeCompte(Partie *P) {                           // appelée au podium : à égalité, tout le groupe a les points de sa place
	if (!S_->actif || S_->comptee || P->enLigne) return; int64_t c[MAXJ]; TOUS(i) { int64_t s = P->j[i].score; if (P->mode == MO_MOTS || P->mode == MO_TICTAC) s = -s; if (P->mode == MO_PLATEAU) s += -100000ll * P->pl.dist[P->pl.pos[i]]; c[i] = P->gagnant[i] ? INT64_MAX : s; }
	TOUS(i) { int d = 0; TOUS(k) d += c[k] > c[i]; S_->gains[i] = SOIREE_POINTS[d] * (S_->etape == S_->n - 1 ? 2 : 1); S_->points[i] += S_->gains[i]; } S_->comptee = true; S_->finie = S_->etape == S_->n - 1;
}
void soireeRangs(const Partie *P, int *r) { TOUS(i) { r[i] = 0; TOUS(k) r[i] += P->so.points[k] > P->so.points[i]; } }
