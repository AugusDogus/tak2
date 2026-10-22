// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct Key { F32 a; F32 t1; F32 b; F32 t2; F32 c; F32 d; F32 hi; F32 lo; U8 type; char p[3]; };
struct T { char a[0x58]; Key k[1]; };
struct O { char a[0xc]; GP(T) t; char b[0x18]; F32 f28; F32 f2c; };
extern "C" { extern F32 lbl_80383BC4[]; }
extern "C" float fn_802922DC(O* o, int idx)
{
    T* t = o->t;
    float one = lbl_80383BC4[0];
    Key* e = (Key*)((char*)t + 0x58 + idx * 0x24);
    float u = one - o->f28 * o->f2c;
    float r;
    switch (e->type) {
    case 0: {
        float s = one - u;
        float ss = s * s;
        r = ss * s * e->a + ss * u * e->b + s * (u * u) * e->c + u * u * u * e->d;
        break;
    }
    case 1: {
        float t1 = e->t1;
        if (u < t1) {
            float a = e->a;
            r = a + (e->b - a) * u / t1;
        } else {
            float t2 = e->t2;
            float lo, hi, w, n;
            if (u < t2) { lo = e->b; w = u - t1; hi = e->c; n = t2 - t1; }
            else { lo = e->c; w = u - t2; hi = e->d; n = one - t2; }
            r = lo + (hi - lo) * w / n;
        }
        break;
    }
    case 2: {
        float a = e->a;
        r = (e->d - a) * u + a;
        break;
    }
    case 3:
        return e->a;
    default:
        return lbl_80383BC4[0];
    }
    float hi = e->hi;
    if (r > hi) return hi;
    float lo = e->lo;
    if (r < lo) return lo;
    return r;
}
