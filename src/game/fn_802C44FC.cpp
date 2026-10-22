#include "port/types.h"
extern "C" void* __builtin_new(unsigned);
extern "C" void* __builtin_vec_new(unsigned);
extern "C" {
extern const F32 lbl_80384AE0[];
}
struct Lst { GP(void) data; S32 count, cap, grow, clear, f14; };
struct O {
    F32 x0, y0, x1, y1; F32 cell, inv; S32 nx, ny; GP(Lst) l; S32 f24; S32 z[6];
};
extern "C" O* fn_802C44FC(O* o, F32* r, float cell, int max)
{
    Lst* l = (Lst*)__builtin_new(0x18);
    int zero = 0;
    void* d = __builtin_vec_new(0x20);
    o->l = l;
    l->data = d;
    l->grow = 8;
    l->f14 = zero;
    l->count = zero;
    l->cap = 8;
    l->clear = zero;
    o->f24 = 1;
    float a = r[0], b = r[2], c = r[3], e = r[1];
    o->y1 = c;
    o->y0 = e;
    o->x0 = a;
    o->x1 = b;
    if (!(a <= b)) {
        o->x1 = a;
        o->x0 = b;
    }
    float f0 = o->y0;
    float f13 = o->y1;
    if (!(f0 <= f13)) {
        o->y1 = f0;
        o->y0 = f13;
    }
    float one = lbl_80384AE0[0];
    float dx = o->x1 - o->x0;
    float dy = o->y1 - o->y0;
    float inv = one / cell;
    o->cell = cell;
    o->inv = inv;
    o->nx = (int)(dx * inv) + 1;
    o->ny = (int)(dy * inv) + 1;
    if (o->nx > max || o->ny > max) {
        float s = one / (float)max;
        float mx = dx * s;
        float my = dy * s;
        float m = my;
        if (mx > my)
            m = mx;
        float inv2 = one / m;
        o->cell = m;
        o->inv = inv2;
        o->nx = (int)(dx * inv2) + 1;
        o->ny = (int)(dy * inv2) + 1;
    }
    o->z[0] = 0;
    o->z[1] = 0;
    o->z[2] = 0;
    o->z[3] = 0;
    o->z[4] = 0;
    o->z[5] = 0;
    return o;
}
