// ppcdiff-run: --sane PPC_POKE=a2+0xc=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=3 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=4 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=5
// ppcdiff-run: --sane PPC_POKE=a2+0xc=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=1,0x92100010=0x41200000,0x92100004=0x40000000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=3,0x92100010=0x40000000,0x92100004=0x40a00000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=4,0x92100010=0x40000000,0x92100004=0x40a00000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=4,0x92100010=0x40000000,0x92100004=0x40000000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=2,0x92100010=0xc0000000,0x92100004=0x40000000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=1,0x92100010=0x3f800000,0x92100004=0x42c80000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=1,0x92100010=0,0x92100004=0x40400000,0x92200038=0x40400000,0x922002d4=0x41200000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_8010AA88(char*, char*, float);
float fn_8018CF54(float);                // sqrt
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
// The quotient b / a would overflow (or a is zero / denormal): compared by the float exponents, as the original does.
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// Launches the player (owner of s) on a ballistic jump to the target record t (position +0, kind +0xc, value
// +0x10): the launch speed is the value itself (kind 1) or sqrt(2 g h) for an apex height h (= value, raised by
// the target's height above the owner for kind 3, and for kinds 4 / 5 when the target is higher). With gravity
// g = owner +0x2d4 the flight time is (v + sqrt(v^2 + 2 g (y - target y))) / g; the horizontal velocity covers
// the distance in that time. Returns 0 when there is no solution; otherwise sets the velocity (+0x64), runs
// fn_8010AA88(s, t, 1000) and keeps the target's +0x14 in +0x170.
extern "C" int fn_8010A8D0(char* s, char* t)
{
    float vy;
    S32 kind = F(S32, t, 0xc);
    if (kind == 1) {
        vy = F(F32, t, 0x10);
    } else {
        float h = F(F32, t, 0x10);
        if (kind == 3 || ((kind == 4 || kind == 5) && !OLe(F(F32, t, 4), F(F32, F(GP(char), s, 0), 0x38))))
            h = h + (F(F32, t, 4) - F(F32, F(GP(char), s, 0), 0x38));
        if (OLt(h, 0.0f)) return 0;
        float g = F(F32, F(GP(char), s, 0), 0x2d4);
        vy = fn_8018CF54((g + g) * h);
    }
    char* own = F(GP(char), s, 0);
    float drop = F(F32, own, 0x38) - F(F32, t, 4);
    float g = F(F32, own, 0x2d4);
    float disc = vy * vy + (g + g) * drop;
    if (!OGe(disc, 0.0f)) return 0;
    float time = (vy + fn_8018CF54(disc)) / F(F32, F(GP(char), s, 0), 0x2d4);
    float inv;
    if (Tiny(time, 1.0f)) inv = 0.0f;
    else inv = 1.0f / time;
    own = F(GP(char), s, 0);
    F(F32, own, 0x64) = inv * (F(F32, t, 0) - F(F32, own, 0x34));
    F(F32, own, 0x68) = vy;
    F(F32, own, 0x6c) = inv * (F(F32, t, 8) - F(F32, own, 0x3c));
    fn_8010AA88(s, t, 1000.0f);
    F(U32, s, 0x170) = F(U32, t, 0x14);
    return 1;
}
