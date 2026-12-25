#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_8015AAA4(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x6b00, 0, 0, 0, 1); }
