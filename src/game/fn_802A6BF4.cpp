#include "port/types.h"
extern "C" const float lbl_803841C0[];
struct T { char pad[0x38]; S32 f38; };
struct Ob { char pad[8]; unsigned char b8; char pad2[7]; S32 c10; char pad3[0x8]; GP(T) p1c; char pad4[0x10]; GP(U32) p30; };
extern "C" int fn_802A6BF4(char* o, int k, S32* cnt, int u1, int u2) {
    GP(Ob)* tb = (GP(Ob)*)(o + 0xf0);
    Ob* e = tb[k];
    if (e) { if (e->p1c->f38) *cnt = *cnt + 4; }
    unsigned char b = e->b8;
    e->b8 = b - 1;
    unsigned v = e->p30[(signed char)b];
    Ob* e2 = tb[k];
    e2->c10 = (int)((float)v * lbl_803841C0[0]);
    return 1;
}
