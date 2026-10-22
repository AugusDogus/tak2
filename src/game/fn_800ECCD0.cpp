// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=0.00005,f2=0.5
// ppcdiff-run: --sane PPC_ARGS=f1=0.5,f2=0.00005
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Rim contact of a wheel/slider (s) in the direction (a, b): nothing (0) for a zero direction. The direction is
// scaled onto the ellipse with half axes +0x144 / +0x14c, pushed out by the reach +0x158 + d, and written to the
// contact record: local point (+0x18; y = +0x158), the point turned by the frame +0x168 (+0xc) and the direction
// (+0: x / +0x1b0 - +0x1a4, 0, z / +0x1b8 - +0x1ac). Returns 1. The third float argument is unused.
extern "C" int fn_800ECCD0(char* s, char* hit, float a, float b, float unused, float d)
{
    if (!OGt(Fabs(a), 0.0001f) && !OGt(Fabs(b), 0.0001f)) return 0;
    float A = F(F32, s, 0x144), B = F(F32, s, 0x14c);
    float t1 = b * A;
    float t2 = a * B;
    float ab = A * B;
    float k = fn_8018CF54((ab * ab) / (t2 * t2 + t1 * t1));
    float x = a * k;
    float z = b * k;
    F(F32, hit, 0x18) = x * (F(F32, s, 0x158) + d);
    float y = F(F32, s, 0x158);
    F(F32, hit, 0x1c) = y;
    float lz = z * (F(F32, s, 0x158) + d);
    F(F32, hit, 0x20) = lz;
    F32* m = (F32*)(s + 0x168);
    float lx = F(F32, hit, 0x18);
    float ox = lz * m[2] + (lx * m[0] + y * m[1]);
    float oy = lz * m[5] + (lx * m[3] + y * m[4]);
    float oz = lz * m[8] + (lx * m[6] + y * m[7]);
    F(F32, hit, 0xc) = ox;
    F(F32, hit, 0x14) = oz;
    F(F32, hit, 0x10) = oy;
    F(F32, hit, 0) = F(F32, hit, 0x18) / F(F32, s, 0x1b0) - F(F32, s, 0x1a4);
    F(F32, hit, 4) = 0.0f;
    F(F32, hit, 8) = F(F32, hit, 0x20) / F(F32, s, 0x1b8) - F(F32, s, 0x1ac);
    return 1;
}
