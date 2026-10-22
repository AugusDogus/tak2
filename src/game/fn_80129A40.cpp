#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_80129A40(char* p) { char* o = PORT_F(GP(char), p, 0); Vec3f t = *(Vec3f*)(o + 0x58); Vec3f f = t; Vec3f s = f * PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x5f4); Vec3f r = *(Vec3f*)(o + 0x64) - s; *(Vec3f*)(o + 0x64) = r; t = r; PORT_F(S32, p, 0x150) = 0; }
