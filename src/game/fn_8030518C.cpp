// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0x3f800000,a1+0x48=0x40400000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3e000000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0xbf000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0xb8d1b717
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x4d000000
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_803042FC(char* o);               // rebuild the source's matrix
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// float -> int as the PowerPC fctiwz does it (saturating, NaN -> 0x80000000).
static inline S32 Trunc(float f)
{
    if ((*(unsigned*)&f & 0x7fffffffu) > 0x7f800000u)
        return (S32)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (S32)0x80000000;
    return (S32)f;
}
// float -> unsigned as the original's conversion sequence does it (negative values wrap to large numbers).
static inline U32 ToU32(float a)
{
    if (OGe(a, 2147483648.0f)) return (U32)Trunc(a - 2147483648.0f) ^ 0x80000000u;
    return (U32)Trunc(a);
}
// Per-frame step of a water ripple source (o) over dt: turns by its rate (+0x6c -> angle +0x68), drifts with its
// owner's current (+0x4c -> +0x14c, +0x150 on x / z), grows or shrinks its size (+0x78) with the rate of its life
// stage (age +0x48 against +0x70 / +0x74: rates +0x7c / +0x80) and fades its alpha (+0x8c: stage limits +0x84 /
// +0x88, rates +0x90 / +0x94). The colour +0x40 becomes white with alpha * 255 clamped to a byte; the matrix is
// rebuilt when the angle or size changed.
extern "C" void fn_8030518C(char* o, float dt)
{
    S32 dirty = 0;
    float turn = F(F32, o, 0x6c);
    if (!OLt(Fabs(turn), 1e-7f)) {
        F(F32, o, 0x68) = turn * dt + F(F32, o, 0x68);
        dirty = 1;
    }
    char* own = F(GP(char), o, 0x4c);
    float nx = dt * F(F32, own, 0x14c) + F(F32, o, 0x50);
    float nz = dt * F(F32, own, 0x150) + F(F32, o, 0x58);
    float y = F(F32, o, 0x54);
    F(F32, o, 0x50) = nx;
    F(F32, o, 0x58) = nz;
    F(volatile F32, o, 0x54) = y;
    float age = F(F32, o, 0x48);
    if (!OLe(age, F(F32, o, 0x70))) {
        F(F32, o, 0x78) = F(F32, o, 0x7c) * dt + F(F32, o, 0x78);
        dirty = 1;
    } else if (!OGe(age, F(F32, o, 0x74))) {
        F(F32, o, 0x78) = F(F32, o, 0x80) * dt + F(F32, o, 0x78);
        dirty = 1;
    }
    age = F(F32, o, 0x48);
    if (!OLe(age, F(F32, o, 0x84))) F(F32, o, 0x8c) = F(F32, o, 0x90) * dt + F(F32, o, 0x8c);
    else if (!OGe(age, F(F32, o, 0x88))) F(F32, o, 0x8c) = F(F32, o, 0x94) * dt + F(F32, o, 0x8c);
    U32 a = ToU32(F(F32, o, 0x8c) * 255.0f);
    if (a >= 0xff) a = 0xff;
    F(U32, o, 0x40) = (a << 24) | 0x00ffffff;
    if (dirty != 0) fn_803042FC(o);
}
