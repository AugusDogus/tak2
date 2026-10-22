#include "port/types.h"
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_8023BD50(char*, int, int);
extern "C" void fn_80115564(char* p, int x) { int b = PORT_F(U8, p, 0x6327); fn_8023BD50(p, b, fn_802AB650(PORT_F(GP(char), p, 0x80), x) != 0); }
