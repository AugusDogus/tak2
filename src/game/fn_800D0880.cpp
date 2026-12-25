#include "port/types.h"
extern "C" F32 lbl_8035CEF8[];
extern "C" F32 lbl_8035CEFC[];
extern "C" void fn_800B6808(char*, int);
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800D0880(char* p) { int s = PORT_F(S32, p, 0x934); switch (s) { case 0: PORT_F(F32, p, 0x830) = lbl_8035CEF8[0]; fn_800B6808(p, 1); CActor_StartAnimation(p, 0x2000, 0, 0, 0); PORT_F(S32, p, 0xa20) = s; PORT_F(S32, p, 0xa24) = s; break; case 1: if (!(PORT_F(F32, p, 0x830) > lbl_8035CEFC[0])) { CEnemy_SetState(p, 5); PORT_F(U32, p, 0x974) |= 2; } break; } }
