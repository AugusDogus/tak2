#include "port/types.h"
extern "C" void fn_80118760(char* p, F32* v, F32* f) { F32* s = (F32*)(p + 0x6514); float x = s[0], y = s[1], z = s[2]; v[0] = x; v[1] = y; v[2] = z; *f = PORT_F(F32, p, 0x6520); }
