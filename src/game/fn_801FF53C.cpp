// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x40a00000,a1+0x2c=0x3f800000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x40a00000,a1+0x2c=0x3f800000 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x3f800000,a1+0x2c=0x40a00000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x3f800000,a1+0x2c=0x40a00000 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x3f800000,a1+0x2c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0,a1+0x2c=0x40a00000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x8c=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=2
#include "port/types.h"
struct M { char p[0x28]; F32 target, speed, rate; char q[0x8c-0x34]; S32 constant; };
static inline float Up(float c, float s, float t) { float v = c + s; if (v > t) return t; return v; }
static inline float Dn(float c, float s, float t) { float v = c - s; if (v < t) return t; return v; }
// Moves the speed (+0x2c) toward the target (+0x28) at the rate (+0x30) over dt; returns the new value.
extern "C" float fn_801FF53C(M* o, float dt)
{
    if (o->constant) return o->target;
    float rate = o->rate;
    if (__builtin_fabsf(rate) < 1e-7f) return o->speed;
    float step = rate * dt;
    float cur = o->speed;
    float tgt = o->target;
    if (cur == tgt) return cur;
    if (cur < tgt) cur = Up(cur, step, tgt);
    else if (cur > tgt) cur = Dn(cur, step, tgt);
    return cur;
}
