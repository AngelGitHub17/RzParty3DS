// Joueur automatique pour les essais dans l'émulateur : make SUF=_robot DEF="-DROBOT=<mini-jeu ou -1> -DHUMAINS=1 -DJOUEURS=4"
#ifndef HUMAINS
#define HUMAINS 1
#endif
#ifndef JOUEURS
#define JOUEURS 4
#endif
#include "../tests/table.h"
static void robot(u32 ms) {
	static u32 g = 7, t, der; static bool lance; t += ms; demo = true;
#ifdef MENUS
	static const Ecran L[] = {A_TITRE, A_SALON, A_AJOUT, A_EDIT, A_MINIS, A_RECORDS, A_MODES}; static int k; if (!lance) { lance = true; avEdit = (Avatar){7, 2, 0, 0, 1, 1, 1, 1}; S.nProfils = 2; strcpy(S.p[0].nom, "Didi"); S.p[0].av = avEdit; strcpy(S.p[1].nom, "Karia"); S.p[1].av = (Avatar){9, 5, 3, 5, 0, 8, 5, 0}; S.r[0].v = 231; strcpy(S.r[0].nom, "Didi"); partieAjoute(&P, "Didi", avEdit, false, 0, 0); for (int i = 0; i < 4; i++) partieAjouteBot(&P); fiche = 1; P.mode = 5; S.defis = 1450; strcpy(S.defisNoms, "Karia"); }
	int n = t / 3000 % 7; if (n != k) { k = n; ecran = L[n]; if (ecran == A_EDIT) { avEdit = avatarHasard(&g); } } return;
#endif
#ifdef SUCC      // les succès : 1 à 8 personnages avec les pièces à débloquer (SUCC=0), ou une vraie partie d'un personnage neuf (SUCC=1)
	demo = false; if (!lance) { S.nProfils = 1; memset(&S.p[0], 0, sizeof S.p[0]); strcpy(S.p[0].nom, "Didi"); S.p[0].av = (Avatar){7, 2, 0, 0, 1, 1, 1, 1}; succesNeuf(0); }
	if (!SUCC) { if (!lance) { lance = true; S.p[0].parties = 12; S.p[0].victoires = 4; uint32_t f = 1 | 1 << 1 | 1 << 3 | 1 << 6; memcpy(S.reserve + 64 + 18, &f, 4); for (int i = 0; i < 8; i++) { Avatar a = {(i * 3 + 7) % 13, (i * 5 + 2) % 13, i % 4, i, 0, i < 6 ? 10 + i : i - 5, i < 6 ? 0 : i, i % 4}; partieAjoute(&P, i ? "Karia" : "Didi", a, i > 0, 0, i ? -1 : 0); } fiche = 0; ecran = A_SALON; } return; }
#endif
	if (!lance) { lance = true; static const char *N[4] = {"Didi", "Karia", "Angel", "Elior"}; for (int i = 0; i < JOUEURS; i++) if (i < HUMAINS) partieAjoute(&P, N[i], (Avatar){(i * 5 + 7) % 13, (i * 3 + 2) % 13, i % 4, i, i, i + 1, i % 6, i % 4}, false, 0,
#ifdef SUCC
			0
#else
			-1
#endif
			); else partieAjouteBot(&P);
		if (ROBOT >= 0) { memset(P.choisis, 0, sizeof P.choisis); P.choisis[ROBOT] = true; } 
#ifdef MODE
		P.mode = MODE; if (MODE == MO_LOTO) P.nHum = HUMAINS;
#endif
		
#ifdef FAUX
		P.reseau = HOTE; P.moi = 0;      // chacun sa console, sans radio : pour voir les écrans des modes à plusieurs 3DS
#endif
		
#ifdef SOIR
		P.so.n = 3; P.so.modes[0] = MO_LIBRE; P.so.modes[1] = MO_TICTAC; P.so.modes[2] = MO_ROUE; P.so.courte = true; soireeLance(&P, 12345); ecran = A_PARTIE; return;
#endif
		partieLance(&P, 12345); ecran = A_PARTIE; if (!HUMAINS) partieFinRapide(&P); }
	Mini *m = &P.m; int h = partieHumain(&P); if (t - der < 60) return; der = t;
	static u32 att;
#ifdef SOIR
	if (P.etape == ET_PODIUM && ecran == A_PARTIE) { static u32 c; if ((c += 60) > 5000) { c = 0; etapeSoiree(); } return; }
#endif
	if (P.etape == ET_PODIUM || pause_) return;
	
#ifdef FAUX
	G.enPartie = true; { static int hf; hf = (hf + 1) % HUMAINS; h = hf; }
#endif
#ifdef LAISSE
	if (P.etape == ET_TABLE && P.tb.phase == LAISSE && P.tb.aQui == h) return;      // cette étape se joue à la main
#endif
	if (P.etape == ET_TABLE) { static uint32_t gt = 3; int v = hasard(&gt) < .03f ? tableIdee(&P, h, &gt) : -99; if (v == -98) { char w[TEXTE]; tableMot(&P, h, &gt, w, sizeof w); tableEcrit(&P, h, w); return; } if (P.mode == MO_DESSIN && P.tb.phase == DE_DESSINE && h == P.tb.vedette) { static int px = 100, py = 75, nt; int k = P.x.de.e.n; if (k > 1200) return; if (nt++ % 40 == 0) { px = entier(&gt, 30, 170); py = entier(&gt, 20, 130); tableEncre(&P, h, k, 255 | (entier(&gt, 0, 10) | entier(&gt, 0, 2) << 4) << 8 | px << 16 | py << 24); } else { px = borne(px + entier(&gt, -12, 12), 2, 198); py = borne(py + entier(&gt, -9, 9), 2, 148); tableEncre(&P, h, k, (int)(px | py << 8 | 0xFEFE0000u)); } return; }
		if (v != -99 && v > -90 && !(v == PASSER && P.t < P.tb.debut + 2500)) tableJoue(&P, h, v); return; }
#ifdef MODE
	if (P.etape == ET_JEU && m->t > 1200) { for (int i = 0; i < P.n; i++) m->pts[i] = 1 + hasard(&g) * 5; m->fini = true; return; }        // pour filmer les modes : les mini-jeux ne durent qu'un instant
#endif
	if (P.etape != ET_JEU) { att += 60; if (att > (ROBOT >= 0 ? 700 : 2600) && P.etape != ET_DECOMPTE) { att = 0; partieSuite(&P); } return; } att = 0;
	if (!P.nHum) { return; } if (m->id == MG_ESCALIER && m->phase == ESC_CACHE) { static u32 c; if ((c += 60) > 1500) { c = 0; partieSuite(&P); } return; } if (h < 0) return;
	float x = hasard(&g);
	if (m->id == MG_TRESOR && m->variante) { static u32 c; if ((c += 60) > 1500) { c = 0; partieSuite(&P); } return; }
#define JOUE(v) partieJoue(&P, h, v)
#define DE(a, b) entier(&g, a, b)
	int t2 = m->t - m->depart; if (m->id > MG_CADEAUX) { int t = t2; switch (m->id) {
#include "../tests/joueur2.h"
	} return; }
	if (h >= 0 && m->id == MG_BAGUETTE) couteau = PARTS[m->demande].v;
	switch (m->id) { case MG_DEGAINE: if (m->phase == DEG_GO && x < .3f) partieJoue(&P, h, 0); break; case MG_CALCUL: if (x < .04f) partieJoue(&P, h, m->q.reponse + (x < .008f)); break; case MG_COULEURS: if (x < .06f) partieJoue(&P, h, x < .01f ? m->c.mot : m->c.encre); break;
		case MG_TAUPES: for (int k = 0; k < MAXTAUPES; k++) if (m->taupes[k].on && m->t > m->taupes[k].de + 350 && x < .3f) partieJoue(&P, h, m->taupes[k].trou); break; case MG_CHRONO: if (m->phase == CH_COURSE && (int)(m->t - m->depart) > m->cible - 200) partieJoue(&P, h, 0); break;
		case MG_ESCALIER: if (x < .05f) partieJoue(&P, h, 1 + (int)(x * 59)); break; case MG_GOBELETS: if (x < .06f) partieJoue(&P, h, m->reponse); break; case MG_TREMPLIN: if (m->phase == TR_COURSE && (int)(m->t - m->depart) > m->cible - 120) partieJoue(&P, h, 0); break;
		case MG_LIANE: if (m->phase == TR_COURSE && (int)(m->t - m->depart) > m->cible * 1.1f) partieJoue(&P, h, 0); break; case MG_PHOTO: if (m->phase == TR_COURSE && (int)(m->t - m->depart) > m->pic - 60) partieJoue(&P, h, 0); break;
		case MG_RESSORT: if (m->phase == TR_COURSE && m->t - m->depart > 2500 && ressortHaut(m, m->t - m->depart) > .85f) partieJoue(&P, h, 0); break;
		case MG_LABYRINTHE: { int q = m->py[h] * LAB + m->px[h]; static const int D[4] = {-LAB, 1, LAB, -1}; if (x < .3f) for (int d = 0; d < 4; d++) if (m->cases[q] >> d & 1 && m->dist[q + D[d]] < m->dist[q]) { partieJoue(&P, h, d); break; } break; }
		case MG_COUPDOEIL: case MG_VAETVIENT: if (x < .03f) partieJoue(&P, h, m->reponse + (x < .01f)); break;
		case MG_BANDITS: for (int k = 0; k < MAXTAUPES; k++) if (m->taupes[k].on && (!m->taupes[k].doree || x < .03f) && m->t > m->taupes[k].de + 350 && x < .3f) partieJoue(&P, h, m->taupes[k].trou); break;
		case MG_CADEAUX: { Tour *u = &m->tours[h]; if (!u->fini && m->t > u->nait + 300 && abs(cadeauCentre(u->nb, m->t - u->nait) - (u->b[u->nb][0] + u->b[u->nb][1]) / 2) < 45) partieJoue(&P, h, 0); break; } }
}
