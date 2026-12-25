// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0,a1+0x124=0
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0x41200000,a1+0x108=0xc2c80000,a1+0x124=0x41200000,a1+0x128=0x42c80000
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0x447a0000,a1+0x108=0xc1200000,a1+0x124=0x447a0000,a1+0x128=0xc0a00000 PPC_ZEROBSS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_803D5280[];             // camera time
static inline float Fabs(float x) { return x < 0.0f ? -x : x; }
struct Ovr {
    char pad[0x20]; Vec3f look, eye; char p38[0xb4];
    Vec3f eyeFrom, eyeTo; F32 eyeDur, eyeStart;
    Vec3f lookFrom, lookTo; F32 lookDur, lookStart;
};
// Smoothstep (3t^2 - 2t^3) between two points.
static inline float Smooth1(float a, float b, float t) { return (b - a) * (3.0f - 2.0f * t) * t * t + a; }
static inline Vec3f Smooth(float t, const Vec3f& a, const Vec3f& b) {
    Vec3f v;
    Vec3f& r = v;
    r.Set(Smooth1(a.x, b.x, t), Smooth1(a.y, b.y, t), Smooth1(a.z, b.z, t));
    return v;
}
// Camera blend step: the eye (+0x2c) and the look-at point (+0x20) are each eased from their start
// value to their goal (+0xec -> +0xf8 over +0x104 since +0x108; +0x10c -> +0x118 over +0x124 since +0x128).
extern "C" void fn_801035FC(Ovr* s)
{
    float t = 1.0f;
    if (!(Fabs(s->eyeDur) < 1e-07f)) {
        t = (lbl_803D5280[0] - s->eyeStart) / s->eyeDur;
        float lo = 0.0f, hi = 1.0f;
        if (!(t >= lo)) t = lo;
        else if (!(t <= hi)) t = hi;
    }
    Vec3f eye;
    eye = Smooth(t, s->eyeFrom, s->eyeTo);
    float u = 1.0f;
    if (!(Fabs(s->lookDur) < 1e-07f)) {
        u = (lbl_803D5280[0] - s->lookStart) / s->lookDur;
        float lo = 0.0f, hi = 1.0f;
        if (!(u >= lo)) u = lo;
        else if (!(u <= hi)) u = hi;
    }
    Vec3f look;
    look = Smooth(u, s->lookFrom, s->lookTo);
    s->eye = eye;
    s->look = look;
}
