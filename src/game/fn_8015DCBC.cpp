#include "port/types.h"
extern "C" void fn_8013DE5C(char*, float, float);
extern "C" void fn_8013DEC4(char*, float, float, float);
extern "C" void fn_8015DCBC(char* p, float a, float b) { char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x2824)) fn_8013DE5C(p, a, b); else if (PORT_F(S32, p, 0x1c4) < 0) fn_8013DEC4(p, a, b, PORT_F(F32, q, 0x634)); else fn_8013DEC4(p, a, b, PORT_F(F32, q, 0x630)); }
