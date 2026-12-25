#include "port/types.h"
struct Pt { F32 t, v; };
// A four-point curve over 0..1: cubic (type 0), linear pieces (1), straight line (2) or constant (3), then clamped.
struct Curve { F32 v0; Pt mid[2]; F32 v1; F32 hi, lo; U8 type; char pad[3]; };
struct O { char a[0x10]; Curve c[1]; };
extern "C" float fn_802A4F04(O* o, int idx, float t)
{
    Curve& c = o->c[idx];
    float r;
    switch (c.type) {
    case 0: {
        float s = 1.0f - t;
        r = s * s * s * c.v0 + 3.0f * s * s * t * c.mid[0].v + 3.0f * s * t * t * c.mid[1].v + t * t * t * c.v1;
        break;
    }
    case 1: {
        Pt* m = c.mid;
        if (!(t >= m->t)) {
            r = c.v0 + (m->v - c.v0) * t / m->t;
        } else {
            Pt* n = &c.mid[1];
            if (!(t >= n->t)) r = m->v + (n->v - m->v) * (t - m->t) / (n->t - m->t);
            else r = n->v + (c.v1 - n->v) * (t - n->t) / (1.0f - n->t);
        }
        break;
    }
    case 2:
        r = c.v0 + (c.v1 - c.v0) * t;
        break;
    case 3:
        return c.v0;
    default:
        return 1.0f;
    }
    if (r > c.hi) return c.hi;
    if (r < c.lo) return c.lo;
    return r;
}
