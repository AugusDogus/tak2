#include "port/types.h"
#include "math/vec.h"
struct Q { Vec3f v; F32 w; };
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
extern "C" void fn_8020FD74(Q*, Q*, float, Q* o);
extern "C" void fn_8020FC30(Q* a, Q* b, float t, Q* o) {
    Q nb;
    float d1 = LenSq(a->v + b->v) + (a->w + b->w) * (a->w + b->w);
    float d2 = LenSq(a->v - b->v) + (a->w - b->w) * (a->w - b->w);
    if (d1 > d2) {
        fn_8020FD74(a, b, t, o);
    } else {
        nb.v = Vec3f(-b->v.x, -b->v.y, -b->v.z);
        nb.w = -b->w;
        fn_8020FD74(a, &nb, t, o);
    }
}
