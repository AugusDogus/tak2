#include "port/types.h"
extern "C" F32 lbl_803641E8[];
extern "C" int fn_801550A4(char* p) { int r = 0; if (PORT_F(S32, p, 0x32c) != 2 && PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), p, 0x80), 0xf0), 0xa) != 0x200 && PORT_F(S32, p, 0x210) <= 2) r = PORT_F(F32, p, 0x6370) <= lbl_803641E8[0]; return r; }
