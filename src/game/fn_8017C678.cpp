#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_8017C678(char* p) { if (PORT_F(S32, p, 0x16c)) { CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x6a00, 1, 1, 0, 1); PORT_F(S32, p, 0x190) = 1; } }
