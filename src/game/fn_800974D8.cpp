#include "port/types.h"
extern "C" float fn_802AB6B8(char*, int);
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_800974D8(char* p, int i) { float f = fn_802AB6B8(p, i); PORT_F(F32, fn_802AB650(p, i), 0x58) = f; }
