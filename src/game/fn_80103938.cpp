#include "port/types.h"
extern "C" const F32 lbl_8035F2C4[];
extern "C" const F32 lbl_8035F2C8[];
struct V3 { S32 x, y, z; };
extern "C" void fn_80103938(char* p) { PORT_F(V3, p, 0xec) = PORT_F(V3, p, 0x2c); float a = lbl_8035F2C4[0]; PORT_F(V3, p, 0xf8) = PORT_F(V3, p, 0x2c); float b = lbl_8035F2C8[0]; PORT_F(F32, p, 0x104) = a; PORT_F(F32, p, 0x108) = b; PORT_F(V3, p, 0x10c) = PORT_F(V3, p, 0x20); PORT_F(V3, p, 0x118) = PORT_F(V3, p, 0x20); PORT_F(F32, p, 0x124) = a; PORT_F(F32, p, 0x128) = b; }
