#include "port/types.h"
struct I3 { S32 a, b, c; };
struct M9 { F32 f[9]; M9& operator=(const M9& o){ f[0]=o.f[0]; f[1]=o.f[1]; f[2]=o.f[2]; f[3]=o.f[3]; f[4]=o.f[4]; f[5]=o.f[5]; f[6]=o.f[6]; f[7]=o.f[7]; f[8]=o.f[8]; return *this; } };
struct S { S32 pad; I3 v4; I3 v10; F32 f1c; GP(M9) m; GP(I3) v; };
struct B { S32 i8; I3 v0c; I3 v18; F32 f24; GP(M9) pm; GP(I3) pv;
    void Set(S* s, M9* a, I3* b) { i8 = 2; pm = a; pv = b; v0c = s->v4; v18 = s->v10; f24 = s->f1c; } };
struct O {
    S32 a0;
    GP(void) vp;
    B b;
    M9 m30;
    I3 v54;
};
extern "C" {
extern char lbl_80384C20[];
}
extern "C" O* fn_802C401C(O* o, int a, S* s) {
    o->a0 = a;
    o->vp = lbl_80384C20;
    o->b.Set(s, &o->m30, &o->v54);
    o->m30 = *s->m;
    o->v54 = *s->v;
    return o;
}
