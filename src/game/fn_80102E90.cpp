// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
// Reset of a camera mode (c; target +0xd4): eye (+0x2c) at the target's position raised by 2 and 3 behind it
// (along the target's forward axis, matrix +0x40 row 2); look-at (+0x20) at the position raised by 1 and 1 ahead.
extern "C" void fn_80102E90(char* c)
{
    char* t = F(GP(char), c, 0xd4);
    F(Vec3f, c, 0x2c) = F(Vec3f, t, 0x34);
    F(Vec3f, c, 0x20) = F(Vec3f, c, 0x2c);
    F(F32, c, 0x30) = F(F32, c, 0x30) + 2.0f;
    t = F(GP(char), c, 0xd4);
    float fx = F(F32, t, 0x58), fy = F(F32, t, 0x5c), fz = F(F32, t, 0x60);
    F(F32, c, 0x24) = F(F32, c, 0x24) + 1.0f;
    float bx = fx * -3.0f, by = fy * -3.0f, bz = fz * -3.0f;
    float ex = F(F32, c, 0x2c) + bx, ey = F(F32, c, 0x30) + by, ez = F(F32, c, 0x34) + bz;
    F(F32, c, 0x2c) = ex;
    F(F32, c, 0x34) = ez;
    F(F32, c, 0x30) = ey;
    float lx = F(F32, c, 0x20) + fx, ly = F(F32, c, 0x24) + fy, lz = F(F32, c, 0x28) + fz;
    F(F32, c, 0x20) = lx;
    F(F32, c, 0x28) = lz;
    F(F32, c, 0x24) = ly;
}
