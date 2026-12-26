// Rendu 3D : fabrique de formes simples (comme Three.js dans la version web) et dessin.
#pragma once
#include "moteur.h"
#include <3ds.h>
#include <citro2d.h>
#include <citro3d.h>

typedef struct { float x, y, z; int8_t n[4]; uint8_t c[4]; } Som;   // n[3] : 127 = couleur unie, sans ombre
typedef struct { Som *v; uint16_t *i; int nBord, n, nv; } Maille;   // les nBord premiers indices ont un contour

// ── Fabrique ── (repère de Three.js : y en haut, visage vers +z)
void fDebut(void);
Maille fFin(void);
void fLibere(Maille *m);
void fRepere(void);                                   // repart du repère d'origine
void fSauve(void); void fRend(void);
void fPlace(float x, float y, float z);
void fTourneX(float a); void fTourneY(float a); void fTourneZ(float a);
void fEchelle(float x, float y, float z);
void fCouleur(uint32_t rvb);
void fUni(bool u); void fBord(bool b); void fDouble(bool d);
void fSphere(float r, int seg, int an);               // sphère entière
void fSphereP(float r, int seg, int an, float t0, float dt);
void fCapsule(float r, float h, int seg);
void fCylindre(float haut, float bas, float h, int seg, bool bouchons);
void fCylindreP(float haut, float bas, float h, int seg, bool bouchons, float a0, float da);
void fCone(float r, float h, int seg);
void fTore(float R, float r, int an, int seg, float arc);
void fBoite(float l, float h, float p);
void fBoiteRonde(float l, float h, float p, float r);
void fProfil(const float (*p)[2], int n, int seg);
void fDisque(float r, int seg);                       // à plat, vers le haut
void fQuad(const float p[4][3], const uint32_t c[4]);
uint32_t melange(uint32_t a, uint32_t b, float k);

// ── Dessin ──
typedef struct { float x, y, z, vx, vy, vz, fov; } Camera;
void rInit(void); void rFin(void);
void rVue(const Camera *c, float iod);                // choisit la caméra et prépare les réglages
void rMaille(const Maille *m, const C3D_Mtx *pose, uint32_t rvb, float alpha, float bord);
void rOmbre(float x, float y, float z, float r, float force);
C3D_Mtx pose(float x, float y, float z, float ry, float s);
extern C3D_RenderTarget *cGauche, *cDroite, *cBas;

// ── Avatars ──
extern const uint32_t PALETTE[NB_COULEURS]; extern uint32_t COULEURS_LIBRES[2 * MAXJ + 2];
static inline uint32_t teinte(int c) { return c < NB_COULEURS ? PALETTE[c] : COULEURS_LIBRES[(c - LIBRE) % (2 * MAXJ + 2)]; }
Maille avatarMaille(const Avatar *a, bool bot, bool dort);
#define ENCRE 0x1E2A4A
#define PI_F 3.14159265f
static inline float borne(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static inline float lisse(float x) { x = borne(x, 0, 1); return x * x * (3 - 2 * x); }
static inline uint32_t c2(uint32_t rvb, int a) { return C2D_Color32(rvb >> 16, rvb >> 8 & 255, rvb & 255, a); }
