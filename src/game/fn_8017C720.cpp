#include "port/types.h"
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_8017C720(char* p) { int s = ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); PORT_F(S32, p, 0x164) = 0; if ((s & 0xff00) == 0x5b00) { if (PORT_F(S32, p, 0x16c)) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x5b03, 1, 1, 0, 1); else CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x5b02, 1, 1, 0, 1); } }
