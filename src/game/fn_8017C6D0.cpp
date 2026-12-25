#include "port/types.h"
extern "C" const F32 lbl_803661F4[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_8017C6D0(char* p) { PORT_F(S32, p, 0x164) = 1; PORT_F(F32, p, 0x168) = lbl_803661F4[0]; return CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x5b00, 1, 1, 0, 1); }
