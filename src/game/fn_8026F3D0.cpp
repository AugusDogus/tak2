#include "port/types.h"
struct V { S32 a, b, c; V() {} };
struct O {
    char pad[0x14];
    GP(void) vp14;
    S32 i18;
    GP(V) p1c;
    char pad2[0x54 - 0x20];
    S32 i54;
    GP(V) p58;
    char pad3[0x78 - 0x5c];
    GP(V) p78;
    GP(V) p7c;
};
extern "C" char lbl_80383010[];
extern "C" void fn_8026E740(O*, int, int, int, int);
extern "C" O* fn_8026F3D0(O* o, int pa4, int pa5, int pa6, int pa7) {
    fn_8026E740(o, pa4, pa5, pa6, pa7);
    int n = o->i54;
    o->vp14 = lbl_80383010;
    V* a = new V[n];
    o->p78 = a;
    for (int i = 0; i < o->i54; i++) o->p78[i] = o->p58[i];
    int m = o->i18;
    V* b = new V[m];
    o->p7c = b;
    for (int i = 0; i < o->i18; i++) o->p7c[i] = o->p1c[i];
    return o;
}
