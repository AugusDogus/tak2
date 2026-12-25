#include "port/types.h"
struct R { S32 f0; char pad[4]; U16 fl; char pad2[6]; S32 f10, f14; F32 f18, f1c; };
extern "C" {
extern const F32 lbl_80384000[];
extern const F32 lbl_80384004[];
R* fn_802A2830(int, int, float, int, int, float, float, int, float);
}
extern "C" int fn_802A0CE8(int a, int b, int c, float f1, float f2, float f3, float f4, float u, float v, int d)
{
    R* r = fn_802A2830(0, -1, f3, 0, c, f1, f2, d, f4);
    if (!r)
        return 0;
    r->f10 = a;
    r->f14 = b;
    r->f18 = u;
    r->f1c = v;
    if (u == lbl_80384000[0] && v == lbl_80384004[0])
        r->fl |= 0x20;
    else if (u != lbl_80384004[0] || v != lbl_80384000[0])
        r->fl |= 0x40;
    return r->f0;
}
