// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
struct Knot { F32 t; F32 v; };
struct Curve { F32 a; Knot k[2]; F32 d; F32 hi; F32 lo; U8 type; char p[3]; };
struct T { char a[0x58]; Curve c[1]; };
struct O { char a[0xc]; GP(T) t; char b[0x18]; F32 f28; F32 f2c; };
extern "C" float fn_802922DC(O* o, int idx)
{
    Curve* e = &o->t->c[idx];
    float u = 1.0f - o->f28 * o->f2c;
    float r;
    switch (e->type) {
    case 0: {
        float s = 1.0f - u;
        r = s * s * s * e->a + s * s * u * e->k[0].v + s * (u * u) * e->k[1].v + u * u * u * e->d;
        break;
    }
    case 1: {
        Knot* k0 = &e->k[0];
        if (u < k0->t) {
            r = e->a + (k0->v - e->a) * u / k0->t;
        } else {
            Knot* k1 = &e->k[1];
            if (u < k1->t) r = k0->v + (k1->v - k0->v) * (u - k0->t) / (k1->t - k0->t);
            else r = k1->v + (e->d - k1->v) * (u - k1->t) / (1.0f - k1->t);
        }
        break;
    }
    case 2:
        r = (e->d - e->a) * u + e->a;
        break;
    case 3:
        return e->a;
    default:
        return 1.0f;
    }
    if (r > e->hi) return e->hi;
    if (r < e->lo) return e->lo;
    return r;
}
