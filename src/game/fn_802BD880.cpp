#include "port/types.h"
extern "C" { extern char lbl_803849F8[]; void fn_802C1468(void* p); }
struct S { GP(void) p0; S32 c4, c8; char pad[0xc]; GP(void) p18; S32 c1c, c20; };
struct O { char pad[0x14]; GP(S) p14; GP(char) vt; };
extern "C" void fn_802BD880(O* o, int a) {
    S* s = o->p14;
    o->vt = lbl_803849F8;
    if (s) {
        if (s->p0) delete s->p0;
        int zero = 0;
        s->c4 = zero;
        S* t = s;
        s->c8 = zero;
        s->p0 = 0;
        if (s->p18) delete s->p18;
        t->c20 = zero;
        s->c1c = zero;
        s->p18 = 0;
        fn_802C1468(s);
        if (s->p18) delete s->p18;
        if (s->p0) delete s->p0;
        delete s;
    }
    if (a & 1) delete o;
}
