#include "port/types.h"
extern "C" int fn_802ABEEC(char*, int);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_8017C720(char* p) { int s = fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); PORT_F(S32, p, 0x164) = 0; if ((s & 0xff00) == 0x5b00) { if (PORT_F(S32, p, 0x16c)) fn_801187FC(PORT_F(GP(char), p, 0), 0x5b03, 1, 1, 0, 1); else fn_801187FC(PORT_F(GP(char), p, 0), 0x5b02, 1, 1, 0, 1); } }
