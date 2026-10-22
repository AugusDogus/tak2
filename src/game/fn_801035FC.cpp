// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0,a1+0x124=0
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0x41200000,a1+0x108=0xc2c80000,a1+0x124=0x41200000,a1+0x128=0x42c80000
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0x447a0000,a1+0x108=0xc1200000,a1+0x124=0x447a0000,a1+0x128=0xc0a00000 PPC_ZEROBSS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_803D5280[];             // camera time
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Smoothstep blend factor pieces of a timed transition: t = clamp((now - start) / dur, 0, 1), or 1 without duration.
static inline float Phase(float dur, float start)
{
    float t = 1.0f;
    if (!OLt(Fabs(dur), 1e-07f)) {
        t = (lbl_803D5280[0] - start) / dur;
        if (!OGe(t, 0.0f)) t = 0.0f;
        else if (!OLe(t, 1.0f)) t = 1.0f;
    }
    return t;
}
static inline float Blend(float from, float to, float w, float t)
{
    return Mulf(Mulf(to - from, w), t) * t + from;
}
// Camera blend step: the look-at point (+0x2c) and the eye (+0x20) are each eased (3t^2 - 2t^3) from their start
// value to their goal (+0xec -> +0xf8 over +0x104 since +0x108; +0x10c -> +0x118 over +0x124 since +0x128).
extern "C" void fn_801035FC(char* s)
{
    float t = Phase(F(F32, s, 0x104), F(F32, s, 0x108));
    float w = 3.0f - (t + t);
    float ax = Blend(F(F32, s, 0xec), F(F32, s, 0xf8), w, t);
    float ay = Blend(F(F32, s, 0xf0), F(F32, s, 0xfc), w, t);
    float az = Blend(F(F32, s, 0xf4), F(F32, s, 0x100), w, t);
    t = Phase(F(F32, s, 0x124), F(F32, s, 0x128));
    w = 3.0f - (t + t);
    float bx = Blend(F(F32, s, 0x10c), F(F32, s, 0x118), w, t);
    float by = Blend(F(F32, s, 0x110), F(F32, s, 0x11c), w, t);
    float bz = Blend(F(F32, s, 0x114), F(F32, s, 0x120), w, t);
    F(F32, s, 0x2c) = ax;
    F(F32, s, 0x34) = az;
    F(F32, s, 0x30) = ay;
    F(F32, s, 0x20) = bx;
    F(F32, s, 0x28) = bz;
    F(F32, s, 0x24) = by;
}
