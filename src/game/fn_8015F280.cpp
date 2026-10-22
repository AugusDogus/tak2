#include "port/types.h"
extern "C" void fn_8013DD04(char*, float);
extern "C" void fn_8015F280(char* p, float pf1) { if (PORT_F(S32, p, 0x16c) != 4) fn_8013DD04(p, pf1); }
