#include "port/types.h"
extern "C" double lbl_8035CEF0[];
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800D07BC(char* p) { char pad[16]; switch (PORT_F(S32, p, 0x934)) { case 0: if (PORT_F(S32, p, 0x824) == 5) CActor_StartAnimation(p, 0x1200, 0, 0, 0); fn_800B6808(p, 1); break; case 1: if (PORT_F(S32, p, 0x500) || PORT_F(F32, p, 0x58c) > lbl_8035CEF0[0]) fn_800B6808(p, 5); break; case 5: CEnemy_SetState(p, 1); break; } }
