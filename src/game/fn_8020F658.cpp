#include "port/types.h"
#include "math/vec.h"
struct Q { Vec3f v; F32 w; };
extern "C" int fn_8020F15C(Q*);
// Linear interpolation of two normalised quaternions along the shorter arc.
extern "C" void fn_8020F658(Q* a, Q* b, float t, Q* o)
{
    int ok1 = fn_8020F15C(a);
    int ok2 = fn_8020F15C(b);
    if (!ok1 || !ok2) return;
    Vec3f nv;
    float nw;
    float dot = (a->v * b->v).Ref().Sum() + a->w * b->w;
    if (!(dot >= 0.0f)) {
        nv = Vec3f(-b->v.x, -b->v.y, -b->v.z);
        nw = -b->w;
    } else {
        nv = b->v;
        nw = b->w;
    }
    float k = 1.0f - t;
    o->v = a->v * k + nv * t;
    o->w = k * a->w + t * nw;
}
