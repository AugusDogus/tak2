#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" F32 lbl_803D5280[];
extern "C" void fn_80103850(char* p, V3* v, float f) { PORT_F(V3, p, 0xec) = PORT_F(V3, p, 0x2c); PORT_F(V3, p, 0xf8) = *v; PORT_F(F32, p, 0x104) = f; PORT_F(F32, p, 0x108) = lbl_803D5280[0]; }
