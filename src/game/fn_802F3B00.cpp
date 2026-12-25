#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct P2 { F32 x, y; };
struct R { S32 k; F32 end, start, v; GP(F32) src; };
struct O { R r[4]; S32 n; };
extern "C" {
extern F32 lbl_803D5280[];
extern P2 lbl_803A9820[];
void fn_802F3CD8(O*);
void fn_802B3720(int, int);
}
extern "C" void fn_802F3B00(O* o)
{
    float t = lbl_803D5280[0];
    int i;
    for (i = 0; i < o->n; i++) {
        if (o->r[i].end <= t) {
            o->r[i].k = 3;
            fn_802F3CD8(o);
            o->n--;
        }
    }
    for (i = 0; i < o->n; i++) {
        R* r = &o->r[i];
        if (r->src) {
            r->v = *r->src;
        } else {
            float f;
            if (r->start < t) f = (t - r->start) / (r->end - r->start);
            else f = 0.0f;
            r->v = 1.0f - f;
        }
    }
    if (o->n > 0)
        fn_802B3720((int)(lbl_803A9820[o->r[0].k].x * o->r[0].v), (int)(lbl_803A9820[o->r[0].k].y * o->r[0].v));
    else
        fn_802B3720(0, 0);
}
