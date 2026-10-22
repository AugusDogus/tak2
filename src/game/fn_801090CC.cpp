#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_801090CC(char* p, Vec3f* v) { Vec3f d = *(Vec3f*)(p + 0x3c) - *v; float l = (d * d).Ref().Sum(); if (!(l >= PORT_F(F32, p, 0xc))) { PORT_F(Vec3f, p, 0x30) = d; PORT_F(F32, p, 0xc) = l; PORT_F(Vec3f, p, 0x10) = *v; } }
