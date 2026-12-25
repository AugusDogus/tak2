#include "port/types.h"
struct M4 {
    F32 m[4][4];
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2]; m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2]; m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0]; m[2][1] = o.m[2][1]; m[2][2] = o.m[2][2]; m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0]; m[3][1] = o.m[3][1]; m[3][2] = o.m[3][2]; m[3][3] = o.m[3][3];
        return *this;
    }
};
struct W4 { S32 w[4]; };
struct Tab { S32 w[117]; };
struct W {
    F32 f00, f04, f08, f0c, f10, f14;
    S32 i18, i1c, i20;
    F32 f24;
    M4 m;
    S32 i68;
    W4 w;
    S32 i7c, i80, i84, i88;
    Tab t;
    S32 i260, i264, i268, i26c, i270, i274;
};
// memberwise copy of a render state record (0x278 bytes)
extern "C" W* fn_802B16C0(W* d, const W* s)
{
    d->f00 = s->f00;
    d->f04 = s->f04;
    d->f08 = s->f08;
    d->f0c = s->f0c;
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->i18 = s->i18;
    d->i1c = s->i1c;
    d->i20 = s->i20;
    d->f24 = s->f24;
    d->m = s->m;
    d->i68 = s->i68;
    d->w = s->w;
    d->i7c = s->i7c;
    d->i80 = s->i80;
    d->i84 = s->i84;
    d->i88 = s->i88;
    d->t = s->t;
    d->i260 = s->i260;
    d->i264 = s->i264;
    d->i268 = s->i268;
    d->i26c = s->i26c;
    d->i270 = s->i270;
    d->i274 = s->i274;
    return d;
}
