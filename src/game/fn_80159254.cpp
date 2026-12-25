#include "port/types.h"
extern "C" F32 lbl_80364948[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_80159254(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x2824) && PORT_F(F32, q, 0x27f8) > lbl_80364948[0]) { CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x5700, 0, 0, 0, 1); PORT_F(S32, p, 0x19c) = 1; } }
