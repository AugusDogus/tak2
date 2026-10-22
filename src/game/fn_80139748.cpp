#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_80083114(char*, V3);
extern "C" void fn_80139748(char* p, V3* v) { char* g = lbl_80404F64; if (PORT_F(GP(char), g, 0x2c)) fn_80083114(PORT_F(GP(char), g, 0x2c), *v); }
