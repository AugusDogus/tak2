#include "port/types.h"
#include "math/vec.h"
struct Q { Vec3f v; F32 w; };
extern "C" void fn_8020FD74(Q*, Q*, float, Q* o);   // o (r5) passes through untouched (retlive --args 2026-10-07)
extern "C" void fn_8020FC30(Q* a, Q* b, float t, Q* o) {
    Vec3f s = a->v + b->v;
    float d1 = (s * s).Ref().Sum() + (a->w + b->w) * (a->w + b->w);
    Vec3f d = a->v - b->v;
    float d2 = (d * d).Ref().Sum() + (a->w - b->w) * (a->w - b->w);
    if (d1 > d2) {
        fn_8020FD74(a, b, t, o);
    } else {
        Q nb;
        nb.v = Vec3f(-b->v.x, -b->v.y, -b->v.z);
        nb.w = -b->w;
        fn_8020FD74(a, &nb, t, o);
    }
}
