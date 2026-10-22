// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0x41200000,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0x41200000,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0x41200000,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0x41200000,a2+0=0x41f00000,a2+4=0x3f800000,a2+8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0x41200000,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0xc1200000,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Put a load of weight w on a bone chain (o) at the point p: p is projected on the chain's axis (+0x90 -> +0x9c);
// the distance of the projection from the start, divided by the chain length +0xa8 and clamped to 0..1, is the load
// position +0x5c; the sag strength +0x44 is w * 9.8 / (stiffness +0x38 * 0.8333); the weight is kept in +0x60 and
// flag 0x80000000 of +0xb8 set.
extern "C" void fn_800AF69C(char* o, Vec3f* p, float w)
{
    float ax = F(F32, o, 0x90), ay = F(F32, o, 0x94), az = F(F32, o, 0x98);
    float ex = F(F32, o, 0x9c) - ax, ey = F(F32, o, 0xa0) - ay, ez = F(F32, o, 0xa4) - az;
    float dx = p->x - ax, dy = p->y - ay, dz = p->z - az;
    float t = (Mulf(dx, ex) + Mulf(dy, ey) + Mulf(dz, ez)) / (Mulf(ex, ex) + Mulf(ey, ey) + Mulf(ez, ez));
    float qx = ax + ex * t, qy = ay + ey * t, qz = az + ez * t;
    float rx = qx - ax, ry = qy - ay, rz = qz - az;
    float v = fn_8018CF54(Mulf(rx, rx) + Mulf(ry, ry) + Mulf(rz, rz)) / F(F32, o, 0xa8);
    float c = 0.0f;
    if (!OLe(v, 0.0f)) c = v;
    float r = 1.0f;
    if (!OGe(c, 1.0f)) r = c;
    float sag = (w * 9.800000190734863f) / (F(F32, o, 0x38) * 0.8333333134651184f);
    F(F32, o, 0x5c) = r;
    F(U32, o, 0xb8) = F(U32, o, 0xb8) | 0x80000000u;
    F(F32, o, 0x60) = w;
    F(F32, o, 0x44) = sag;
}
