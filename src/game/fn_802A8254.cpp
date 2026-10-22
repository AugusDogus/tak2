#include "port/types.h"
struct S1 { char pad[0x38]; S32 f38; };
struct E { char pad[8]; signed char b; char pad1[0x14 - 9]; S32 f14; char pad2[4]; GP(S1) s; char pad3[0x30 - 0x20]; GP(U32) tbl; };
struct O { char pad[0xf0]; GP(E) e[1]; char pad2[0x108 - 0xf4 - 0]; };
struct O2 { char pad[0xf0]; GP(E) e[6]; U16 h; };
extern "C" {
extern const F32 lbl_803841D8[];
}
extern "C" int fn_802A8254(O2* o, int idx, S32* cnt, int unused, int unused2)
{
    E* e = o->e[idx];
    if (e) {
        if (e->s->f38)
            *cnt = *cnt + 4;
    }
    int b = e->b;
    e->b = b - 1;
    float t = (float)o->h * lbl_803841D8[0];
    unsigned v = (unsigned)t;
    unsigned lim = e->tbl[b];
    o->e[idx]->f14 = v >= lim;
    return 0;
}
