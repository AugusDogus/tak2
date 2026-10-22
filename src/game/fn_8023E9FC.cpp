#include "port/types.h"
#include "game/vtab.h"
struct P { char pad0; unsigned char b1; U16 h2; char pad[0x78 - 4]; GP(S32) p78; };
struct O {
    char pad[8];
    S32 n;
    char pad1[4];
    S32 i10;
    F32 f14, f18;
    char pad2[0x34 - 0x1c];
    VS6(a)
    virtual void Done();
};
extern "C" {
extern F32 lbl_803807F0[];
extern F32 lbl_803807F4[];
int fn_8023EB18(O*, int, int, void*);
float fn_8018CF54(float);
}
extern "C" int fn_8023E9FC(O* o, P* p, int a) {
    float K = lbl_803807F0[0];
    int sel;
    char buf[0x10];
    if (p->b1 & 0x20) {
        sel = 0;
    } else if (!(p->h2 & 4)) {
        sel = (int)p->p78;
    } else {
        S32* t = p->p78;
        if (!(K >= ((F32*)t)[2])) sel = t[0];
        else if (!(K >= ((F32*)t)[3])) sel = t[1];
        else sel = t[2];
    }
    o->f14 = lbl_803807F0[0];
    for (int i = 1; i < o->n; i++) {
        if (!fn_8023EB18(o, i, sel, buf)) return 0;
    }
    o->f14 = fn_8018CF54(o->f14);
    o->i10 = a;
    o->f18 = lbl_803807F4[0];
    o->Done();
    return 1;
}
