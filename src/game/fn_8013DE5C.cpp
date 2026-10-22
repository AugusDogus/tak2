#include "port/types.h"
extern "C" float fn_80140E24(char*, int, int);
extern "C" void fn_8013DEC4(char*, float, float, float);
extern "C" void fn_8013DE5C(char* p, float a, float b) { char* q = PORT_F(GP(char), p, 0xf0); fn_8013DEC4(p, a, b, fn_80140E24(q + 0x128, PORT_F(S32, q, 0x282c), PORT_F(S32, q, 0x2824))); }
