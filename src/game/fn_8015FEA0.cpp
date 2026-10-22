#include "port/types.h"
extern "C" void fn_8013DE5C(char*, float, float);
extern "C" void fn_8015FEA0(char* p, float a, float b) { switch (PORT_F(S32, p, 0x16c)) { case 0: case 5: fn_8013DE5C(p, a, b); break; case 1: case 2: case 3: case 4: break; default: break; } }
