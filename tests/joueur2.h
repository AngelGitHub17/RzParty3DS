// Façon de jouer d'un humain simulé aux jeux de jeux2.c : morceau de switch partagé par les essais sur PC et l'émulateur.
// Attend m, h, t (temps depuis m->depart), x (hasard 0 à 1), JOUE(v) et DE(a, b).
		case MG_ARTIFICE: if (m->phase == CH_COURSE && t >= m->cible) JOUE(0); break;
		case MG_CHAMBOULE: if (m->phase == CH_COURSE && t > 400 && fabsf(viseur(m, t) - m->f0) < .08f) JOUE(0); break;
		case MG_PAS: if (m->phase == CH_COURSE && t >= m->cible * m->demande) JOUE(0); break;
		case MG_AIGUILLAGES: if (m->phase == J_JEU && x < .02f) for (int s = 0; s < 8; s++) if (m->suite[s] == m->reponse) JOUE(s); break;
		case MG_ALUNISSAGE: if (m->phase == J_JEU && !m->cou[h].fini) JOUE(m->cou[h].v > (m->cou[h].nAct & 1 ? .8f : 1.4f) + m->cou[h].x * .2f); break;
		case MG_HAIES: if (m->phase == J_JEU) for (int q = 0; q < m->nHaies; q++) if (m->haies[q] > m->cou[h].x && m->haies[q] - m->cou[h].x < 1.6f && m->t >= m->depart + m->cou[h].airFin) JOUE(1); break;
		case MG_BAGUETTE: if (m->phase == J_JEU && x < .02f) JOUE((int)(PARTS[m->demande].v * 1000)); break;
		case MG_BALLONS: for (int q = 0; q < MAXBAL; q++) if (m->bal[q].on && m->t > m->bal[q].de + 400 && m->t < m->bal[q].de + 4000 && m->bal[q].coul == m->demande && !m->tapee[h][m->bal[q].id]) JOUE(m->bal[q].id); break;
		case MG_BOMBE: if (m->phase == J_JEU && m->porteur == h && x < .08f) for (int q = 0; q < 8; q++) if (m->lettres[q] == m->mot[m->nSuite]) { JOUE(q); break; } break;
		case MG_ESCARGOTS: if (m->phase == J_JEU && m->t % 144 < 17) JOUE(1); break;
		case MG_GLACES: if (m->phase == J_JEU && !m->verdict[h] && x < .05f) JOUE(m->suite[m->nMien[h]]); break;
		case MG_MEMOIRE: if (m->phase == J_JEU && m->verdict[h] >= 0 && x < .05f && m->nMien[h] < (m->variante == MEM_DISPARU ? 1 : m->nSuite)) JOUE(m->variante == MEM_DISPARU ? m->reponse : m->suite[m->nMien[h]]); break;
		case MG_MOUTON: case MG_OMBRES: case MG_VISAGE: if (m->phase == J_JEU && x < .02f) JOUE(m->reponse); break;
		case MG_PAIRES: if (x < .05f) JOUE(DE(0, 15)); break;
		case MG_PENALTY: if (m->phase == J_JEU && m->choix[h] < 0 && t % 1400 > 520 && t % 1400 < 540) JOUE(DE(0, 2)); break;
		case MG_PERLES: for (int q = 0; q < MAXTAUPES; q++) if (m->taupes[q].on && m->taupes[q].genre < 2 && m->t > m->taupes[q].de + 200 && m->t < m->taupes[q].a - 300 && !m->tapee[h][m->taupes[q].id]) JOUE(m->taupes[q].id); break;
		case MG_PIRATAGE: if (x < .02f) JOUE(DE(0, 5)); break;
		case MG_PUZZLE: if (x < .02f) JOUE(m->carte.bon); break;
		case MG_TRESOR: if (m->phase == J_JEU && x < .02f) JOUE(DE(0, 4)); break;
		case MG_TRI: if (x < .04f) { int mi = 9999; int r = 0; for (int q = 0; q < m->nSerie; q++) { int c = 0; for (int z = 0; z < m->nSerie; z++) c += m->serie[z] < m->serie[q]; if (c == m->hauteur[h]) mi = m->serie[q]; } (void)r; JOUE(mi); } break;
		case MG_ZAPPEUR: if (m->phase == J_JEU && m->mouv == m->nMouv && !m->verdict[h] && m->t > m->mouvA + 250) JOUE(m->mouv); break;
