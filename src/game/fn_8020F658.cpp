#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Q { V3 v; F32 w; };
extern "C" {
extern const F32 lbl_8037ED9C[];
extern const F32 lbl_8037EDA0[];
int fn_8020F15C(Q*);
}
extern "C" void fn_8020F658(Q* a, Q* b, float t, Q* o)
{
    int ok1 = fn_8020F15C(a);
    if (ok1 && fn_8020F15C(b)) {
        V3 p(a->v.x * b->v.x, a->v.y * b->v.y, a->v.z * b->v.z);
        float dot = p.x + p.y + p.z + a->w * b->w;
        V3 nb;
        float nw;
        if (!(dot >= lbl_8037ED9C[0])) {
            nb = V3(-b->v.x, -b->v.y, -b->v.z);
            nw = -b->w;
        } else {
            nb = b->v;
            nw = b->w;
        }
        float k = lbl_8037EDA0[0] - t;
        V3 s(a->v.x * k, a->v.y * k, a->v.z * k);
        V3 u(nb.x * t, nb.y * t, nb.z * t);
        o->v = V3(s.x + u.x, s.y + u.y, s.z + u.z);
        o->w = k * a->w + t * nw;
    }
}
