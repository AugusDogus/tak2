#include "port/types.h"
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_80097524(char* p, int i) { int f = 1; if (!fn_802AB650(p, i)) f = 0; char* o = fn_802AB650(p, i); if (f) PORT_F(U32, o, 0x70) |= 1; else PORT_F(U32, o, 0x70) &= ~1; }
