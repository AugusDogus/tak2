#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" F32 lbl_803D5280[];
extern "C" void fn_801038A0(char* p, V3* v, float f) { PORT_F(V3, p, 0x10c) = PORT_F(V3, p, 0x20); PORT_F(V3, p, 0x118) = *v; PORT_F(F32, p, 0x124) = f; PORT_F(F32, p, 0x128) = lbl_803D5280[0]; }
