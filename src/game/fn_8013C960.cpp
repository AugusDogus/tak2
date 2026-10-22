#include "port/types.h"
extern "C" GP(char) lbl_803A2FDC[];
extern "C" F32 lbl_80361A78[];
extern "C" void fn_801C0C2C(char*, char*, int, float, float);
extern "C" void fn_8013C960(char* p, int i, float a) { char* s = lbl_803A2FDC[i]; if (s) fn_801C0C2C(s, PORT_F(GP(char), p, 0) + 0x34, 0, a, lbl_80361A78[0]); }
