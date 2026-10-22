#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" void fn_80185A6C(char* p, V3* v) { PORT_F(S32, p, 0) = 1; PORT_F(V3, p, 0x14) = *v; }
