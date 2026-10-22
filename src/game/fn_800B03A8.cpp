// ppcdiff-run: --sane PPC_POKE=a1+0x60=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3e800000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x3f000000,a1+0x64=0x3f800000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f666666,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x3e000000,a1+0x64=0x41200000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f200000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x40800000,a1+0x64=0x3f800000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f200000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0,a1+0x64=0x3f800000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f200000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x3f000000,a1+0x64=0,a1+0x68=0
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
// Speed limit of a seesaw-like prop (s) by its load (+0x5c; skipped while +0x60 is 0): the wanted 2-D velocity
// (+0x64..+0x70) is taken over (+0x80..+0x8c); the limit +0x54 is +0x38 times a factor that ramps up to 1 at
// load +0x3c and falls off again above +0x40. When the limit grew, the velocity keeps its share of the limit
// (rescaled by new / old). Flag 0x20000000 of +0xb8 is set when the speed exceeds 5/6 of the limit (+0x58 holds
// that threshold squared).
extern "C" void fn_800B03A8(char* s)
{
    F(U32, s, 0x80) = F(U32, s, 0x64);
    F(U32, s, 0x84) = F(U32, s, 0x68);
    F(U32, s, 0x88) = F(U32, s, 0x6c);
    F(U32, s, 0x8c) = F(U32, s, 0x70);
    if (F(F32, s, 0x60) == 0.0f) return;
    float load = F(F32, s, 0x5c);
    float lo = F(F32, s, 0x3c);
    float f = 1.0f;
    float old = F(F32, s, 0x54);
    if (!OGe(load, lo)) {
        f = load / lo;
    } else {
        float hi = F(F32, s, 0x40);
        if (!OLe(load, hi)) f = 1.0f - (load - hi) / (1.0f - hi);
    }
    F(F32, s, 0x54) = f * F(F32, s, 0x38);
    float m2 = F(F32, s, 0x80) * F(F32, s, 0x80) + F(F32, s, 0x84) * F(F32, s, 0x84);
    if (!OGe(old, F(F32, s, 0x54)) && old != 0.0f && m2 != 0.0f) {
        float ratio = fn_8018CF54(m2) / old;
        float target = F(F32, s, 0x54) * ratio;
        float inv = 1.0f / fn_8018CF54(F(F32, s, 0x80) * F(F32, s, 0x80) + F(F32, s, 0x84) * F(F32, s, 0x84));
        F(F32, s, 0x80) = F(F32, s, 0x80) * inv;
        F(F32, s, 0x84) = F(F32, s, 0x84) * inv;
        F(F32, s, 0x80) = F(F32, s, 0x80) * target;
        F(F32, s, 0x84) = F(F32, s, 0x84) * target;
        m2 = F(F32, s, 0x80) * F(F32, s, 0x80) + F(F32, s, 0x84) * F(F32, s, 0x84);
    }
    float lim = F(F32, s, 0x54) * F(F32, s, 0x54) * 0.6944444179534912f;
    F(F32, s, 0x58) = lim;
    if (!OLe(m2, lim)) F(U32, s, 0xb8) |= 0x20000000;
}
