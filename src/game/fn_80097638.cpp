#include "port/types.h"
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_802AB5A4(char*, int, float);
extern "C" void fn_80097638(char* p, int b) { fn_802AB5A4(p, b, PORT_F(F32, fn_802AB650(p, b), 0x58)); }
