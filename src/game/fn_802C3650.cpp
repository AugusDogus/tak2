#include "port/types.h"
extern "C" { extern char lbl_80384BC0[]; extern char lbl_80384BF0[]; }
struct S {
    S32 a; char b[0x1c]; GP(char) p20; GP(char) p24; char c28[0x24]; char c4c[0xc];
    S() { p20 = c28; p24 = c4c; }
};
struct E {
    GP(void) vt; S s;
    E() { vt = lbl_80384BF0; s.a = 2; }
};
struct O { GP(void) vt; S32 v4; GP(E) e; S32 vc; S32 v10; S32 v14; };
extern "C" O* fn_802C3650(O* o, int a, int n)
{
    o->v10 = n;
    o->vc = n;
    o->v14 = n;
    o->vt = lbl_80384BC0;
    o->v4 = a;
    o->e = new E[n];
    return o;
}
