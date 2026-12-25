#include "port/types.h"
extern "C" F32 lbl_80364B10[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void fn_80130734(char*);
extern "C" void fn_8015C718(char* p) { if (PORT_F(S32, p, 0x120)) { CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x6600, 0, 0, 0, 1); CActor_StartAnimation(PORT_F(GP(char), p, 0x120), 0x400, 0, 0, 0); PORT_F(F32, p, 0x4cc) = lbl_80364B10[0]; } else fn_80130734(PORT_F(GP(char), p, 0xf0)); }
