#include "port/types.h"
extern "C" F32 lbl_8035BFD4[];
extern "C" F32 lbl_8035BFD8[];
extern "C" void fn_800B6808(char*, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" int fn_800B78E0(char* p) { int b = 0; switch (PORT_F(S32, p, 0x824)) { case 4: case 10: if (b) fn_800B6808(p, 5); return 1; case 6: if (PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0x908), 0x80), 0xf4), 0xa) == 0x500) PORT_F(F32, p, 0x830) -= lbl_8035BFD4[0]; if (!(PORT_F(F32, p, 0x830) > lbl_8035BFD8[0])) CEnemy_SetState(p, 5); return 1; case 0: return 1; } return 0; }
