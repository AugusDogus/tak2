#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" const float lbl_80384280[];
struct T { char pad[0x38]; S32 f38; };
struct Ob { char pad[8]; signed char b8; char pad2[0x13]; GP(T) p1c; char pad3[0x10]; GP(S32) p30; GP(unsigned char) p34; };
extern "C" int fn_802AAF28(char* o, int k, S32* cnt) {
    GP(Ob)* tb = (GP(Ob)*)(o + 0xf0);
    Ob* e = tb[k];
    if (e) { if (e->p1c->f38) *cnt = *cnt + 4; }
    int idx = e->b8;
    unsigned char c = e->p34[idx];
    S32* p = e->p30;
    if (c == 1) {
        int v = p[idx];
        if (v < 0) p[idx] = -v;
        e->p34[e->b8] = c;
    } else {
        float f = ((F32*)p)[idx];
        if (f < lbl_80384280[0]) ((F32*)p)[idx] = -f;
        e->p34[e->b8] = 2;
    }
    return 0;
}
