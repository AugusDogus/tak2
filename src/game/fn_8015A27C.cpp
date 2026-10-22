#include "port/types.h"
extern "C" char lbl_80360E14[];
extern "C" int fn_802ABEEC(char*, int);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_8015A27C(char* p) { short s = fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { if (s != 0x4500) fn_801187FC(PORT_F(GP(char), p, 0), 0x4500, 0, 1, 0, 1); fn_801150F4(PORT_F(GP(char), p, 0), lbl_80360E14, 1, 0); } }
