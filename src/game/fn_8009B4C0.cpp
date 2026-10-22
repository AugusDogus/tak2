#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" void fn_8009B4C0(char* p, S32* a, V3* b, V3* c, GP(char)* d) { *a = PORT_F(S32, p, 0); *b = PORT_F(V3, p, 4); *c = PORT_F(V3, p, 0x10); *d = p + 0x1c; }
