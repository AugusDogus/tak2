#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O { char pad[0x5c]; char pad1[0x1c]; U32 fl; F32 f7c, f80, f84; S32 f88, f8c; };
struct O2 { char pad[0x6c]; V3 v; U32 fl; F32 f7c, f80, f84; S32 f88, f8c; };
extern "C" {
extern const F32 lbl_80384AA8[];
extern const F32 lbl_80384AAC[];
extern const F32 lbl_80384AB0[];
extern const F32 lbl_80384AB4[];
extern const F32 lbl_80384AB8[];
extern U32 lbl_80406FD0;
extern U32 lbl_80406FAC;
extern U32 lbl_80406FA4;
extern U32 lbl_80406FA8;
extern U32 lbl_80406FD8;
}
extern "C" void fn_802C3394(O2* o)
{
    V3 sq;
    sq.x = o->v.x * o->v.x;
    sq.y = o->v.y * o->v.y;
    sq.z = o->v.z * o->v.z;
    if (!(__builtin_fabsf(sq.x + sq.y + sq.z) >= lbl_80384AA8[0])) {
        o->v.x = lbl_80384AAC[0];
        o->v.z = lbl_80384AB0[0];
        o->v.y = lbl_80384AAC[0];
        unsigned m = lbl_80406FD0;
        unsigned f = o->fl;
        unsigned val = lbl_80406FAC;
        o->f80 = lbl_80384AAC[0];
        o->f7c = lbl_80384AAC[0];
        o->fl = (f & ~m) | (val & m);
    }
    int b = 1;
    unsigned f = o->fl;
    unsigned t = lbl_80406FA4;
    if (!(f & t))
        b = 0;
    if (!b) {
        unsigned m = lbl_80406FD0;
        o->f7c = lbl_80384AB4[0];
        o->fl = f | (t & m);
    }
    b = 1;
    f = o->fl;
    t = lbl_80406FA8;
    if (!(f & t))
        b = 0;
    if (!b) {
        unsigned m = lbl_80406FD0;
        o->f80 = lbl_80384AB8[0];
        o->fl = f | (t & m);
    }
    unsigned sel = lbl_80406FD8;
    f = o->fl;
    o->f8c = 1;
    o->f88 = 0;
    sel = f & sel;
    if (sel == 0x10)
        o->f84 = o->f80;
    else if (sel == 0x20)
        o->f84 = o->f7c;
}
