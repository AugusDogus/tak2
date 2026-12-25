#include "port/types.h"
extern "C" char* ts_PopInt(char*, int);
extern "C" void Light__Enable(char* p, int i) { int f = 1; if (!ts_PopInt(p, i)) f = 0; char* o = ts_PopInt(p, i); if (f) PORT_F(U32, o, 0x70) |= 1; else PORT_F(U32, o, 0x70) &= ~1; }
