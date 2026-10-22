#include "port/types.h"
struct S1 { char pad[0x38]; S32 f38; };
struct E { char pad[8]; signed char b; char pad1[0x14 - 9]; S32 f14; char pad2[4]; GP(S1) s; char pad3[0x30 - 0x20]; GP(U32) tbl; };
struct O { char pad[0xf0]; GP(E) e[6]; };
extern "C" {
extern const F32 lbl_80384260[];
}
extern "C" int fn_802AA66C(O* o, int idx, S32* cnt, int unused, int unused2)
{
    E* e = o->e[idx];
    if (e) {
        if (e->s->f38)
            *cnt = *cnt + 4;
    }
    int b = e->b;
    U32* tb = e->tbl;
    e->b = b - 1;
    e->b = b - 2;
    unsigned sel = tb[b];
    unsigned lim = tb[(signed char)(b - 1)];
    unsigned short h = *(U16*)((char*)o + sel * 0x14 + 0x108);
    float t = (float)h * lbl_80384260[0];
    unsigned v = (unsigned)t;
    o->e[idx]->f14 = v >= lim;
    return 0;
}
