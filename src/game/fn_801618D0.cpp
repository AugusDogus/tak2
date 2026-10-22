#include "port/types.h"
extern "C" void fn_8013DE5C(char*, float, float);
extern "C" void fn_8013DEC4(char*, float, float, float);
extern "C" void fn_801618D0(char* p, float a, float b) { if (PORT_F(S32, p, 0x21c)) return; char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x2824)) fn_8013DE5C(p, a, b); else if (PORT_F(S32, p, 0x1f8)) { PORT_F(F32, p, 0x1f4) = a; fn_8013DEC4(p, a, b, PORT_F(F32, q, 0x61c)); } else fn_8013DEC4(p, a, b, PORT_F(F32, q, 0x620)); }
