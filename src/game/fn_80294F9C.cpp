#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x7c]; F32 f84; F32 f88; char b[0x84]; };
extern "C" { extern GP(Ent) gParticleEmitters[]; extern F32 lbl_80383CBC[], lbl_80383CC0[]; }
extern "C" int fn_80294F9C(unsigned h, float a, float b)
{
    Ent* e = &gParticleEmitters[0][h >> 16];
    if (e->id != h) return 0;
    float k = lbl_80383CBC[0];
    float eps = lbl_80383CC0[0];
    if (__builtin_fabsf(a - k) < eps) a = k;
    if (__builtin_fabsf(b - k) < eps) b = k;
    if (a != k) {
        float m = k;
        if (a < k) m = a;
        e->f84 = m;
    }
    if (b != lbl_80383CBC[0]) {
        float m = lbl_80383CBC[0];
        if (b < m) m = b;
        e->f88 = m;
    }
    return 1;
}
