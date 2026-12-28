// RzParty 3DS - DidiKaria, NounoursCorp
#include "appli.h"
#include "liaison.h"
#include <stdlib.h>
#include <string.h>
Partie P; float temps;
u32 __stacksize__ = 128 * 1024;
#ifdef ROBOT
#include "robot.h"
#endif
int main(void) {
	gfxInitDefault(); gfxSet3D(true); romfsInit(); cfguInit(); C3D_Init(0x80000); C2D_Init(8192); C2D_Prepare();
	rInit(); uiInit(); partieReglages(&P); sauveLit(); scInit(); sonInit(); ligneDebut(&P);
	u64 av = osGetTime(); u32 reste = 0;
	while (aptMainLoop()) {
		u64 t = osGetTime(); u32 ms = t - av; av = t; if (ms > 100) ms = 100;
#ifdef ACCEL
		ms *= ACCEL;
#endif
		float dt = ms / 1000.f; temps += dt;
		hidScanInput(); uiDebut();
#ifdef ROBOT
		robot(ms);
#endif
		if (ecran == A_TITRE && (E.bas & KEY_START)) break;
		ligneMaj((uint32_t)t);
		sfMaj(ms);
		if (P.reseau ? P.reseau == HOTE && G.enPartie : ecran == A_PARTIE && !pause_ && !P.enLigne) { reste += ms; while (reste >= 8) { partieAvance(&P, 8); reste -= 8; } }
		ecranAvant(); scMaj(dt); sonMaj(dt);
		float relief = osGet3DSliderState() * .22f;
		C3D_FrameBegin(C3D_FRAME_SYNCDRAW); encrePrepare();
		C2D_Prepare(); C2D_TargetClear(cBas, C2D_Color32(0x9A, 0xD6, 0xFB, 255)); C2D_SceneBegin(cBas); ecranBas(); C2D_Flush(); uiFin();   // les commandes d'abord : l'image du haut montre déjà leur effet
		for (int o = 0; o < (relief > 0 ? 2 : 1); o++) {
			C3D_RenderTarget *c = o ? cDroite : cGauche; C3D_RenderTargetClear(c, C3D_CLEAR_ALL, 0x5EB8F2FF, 0); C3D_FrameDrawOn(c); scDessine(o ? relief : -relief);
			C2D_Prepare(); C2D_SceneBegin(c); C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR); scPar_dessus(); C2D_Flush();
		}
		C3D_FrameEnd(0);
	}
	if (P.enLigne) ligneQuitte();
	sfFin(); lieFin(); sonFin(); scFin(); rFin(); C2D_Fini(); C3D_Fini(); cfguExit(); romfsExit(); gfxExit(); return 0;
}
