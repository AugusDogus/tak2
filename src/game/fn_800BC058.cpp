#include "port/types.h"
extern "C" F32 lbl_8035C24C[];
extern "C" F32 lbl_8035C250[];
extern "C" F32 lbl_803D527C[];
extern "C" S32 lbl_80405F88;
extern "C" void fn_800DA868(char*, int, int, int);
extern "C" float RandRange(S32*, float, float);
extern "C" void fn_800B6808(char*, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800BC058(char* p) { if (PORT_F(S32, p, 0x960)) return; switch (PORT_F(S32, p, 0x934)) { case 0: if (PORT_F(GP(char), p, 0xa7c)) { fn_800DA868(PORT_F(GP(char), p, 0xa7c), 2, 0, 1); fn_800DA868(PORT_F(GP(char), p, 0xa7c), 2, 2, 1); } { float now = lbl_803D527C[0]; float r = RandRange(&lbl_80405F88, lbl_8035C24C[0], lbl_8035C250[0]); PORT_F(F32, p, 0x968) = now + r; } fn_800B6808(p, 1); break; case 1: if (lbl_803D527C[0] > PORT_F(F32, p, 0x968)) fn_800B6808(p, 5); break; case 5: CEnemy_SetState(p, 7); break; } }
