#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80360A70[];
extern "C" void fn_8014E9A8(char*);
extern "C" void fn_801240F8(char* p) { switch (PORT_F(S32, p, 0x1a4)) { case 0: { float k = lbl_80360A70[0]; ((Vec3f*)(PORT_F(GP(char), p, 0xf0) + 0x570))->Set(k, k, k); break; } case 1: { float k = lbl_80360A70[0]; ((Vec3f*)(PORT_F(GP(char), p, 0xf0) + 0x570))->Set(k, k, PORT_F(F32, p, 0x1c8)); break; } case 2: { PORT_F(F32, p, 0x1b0) = PORT_F(F32, p, 0x1ac); float z = PORT_F(F32, p, 0x1cc); float k = lbl_80360A70[0]; ((Vec3f*)(PORT_F(GP(char), p, 0xf0) + 0x570))->Set(k, k, z); break; } case 3: { PORT_F(F32, p, 0x1b0) = PORT_F(F32, p, 0x1ac); Vec3f v = *(Vec3f*)(p + 0x1d0) * (PORT_F(F32, p, 0x1dc) * PORT_F(F32, p, 0x1e0)); PORT_F(Vec3f, PORT_F(GP(char), p, 0xf0), 0x570) = v; break; } } fn_8014E9A8(PORT_F(GP(char), p, 0xf0)); }
