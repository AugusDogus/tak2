#include "port/types.h"
extern "C" float fn_802F4288(void* g, float a, float b);
extern "C" char lbl_803E3BFC[]; extern "C" const float lbl_8038ACA0[];
struct Q { F32 x, y, z; };
struct O { char pad[0x27c]; Q v; F32 s; };
extern "C" float fn_802FFF0C(O* o, float a, float b, float c) {
    char* g = lbl_803E3BFC;
    Q* p = &o->v;
    float y = p->y;
    float t = fn_802F4288(g, a * o->s, b * o->v.x);
    t *= fn_802F4288(g, a * o->s, c * p->z + lbl_8038ACA0[0]);
    return y * t;
}
