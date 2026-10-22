#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { extern const F32 lbl_80384238[]; }
struct T { char pad[0x38]; S32 f38; };
struct Ob { char pad[8]; signed char b8; char pad2[0x13]; GP(T) p1c; char pad3[0x10]; GP(S32) p30; GP(unsigned char) p34; };
extern "C" int fn_802A9698(char* o, int k, S32* cnt) {
    Ob* e = *(GP(Ob)*)((char*)(int)(GP(Ob)*)(o + 0xf0) + (k << 2));
    if (e) { if (e->p1c->f38) *cnt = *cnt + 4; }
    int idx = e->b8;
    S32* p = e->p30;
    if (e->p34[idx] == 1) ((F32*)p)[idx] = (float)p[idx];
    int f;
    if (((F32*)p)[idx] == lbl_80384238[0]) f = 1; else f = 0;
    e->p30[e->b8] = f;
    e->p34[e->b8] = 1;
    return 0;
}
