#include "port/types.h"
struct C { U8 r, g, b, a; };
extern "C" C fn_80307FE8(int x, U8* s) { C c; c.r = s[3]; c.g = s[7]; c.b = s[0xb]; c.a = s[0xf]; return c; }
