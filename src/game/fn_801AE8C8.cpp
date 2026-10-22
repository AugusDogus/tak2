#include "port/types.h"
struct Ob { char d[0xe8];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void A();
};
struct S48 { S32 a[12]; };
struct Hud { char pad[0x32c]; S48 s; };
struct O { char pad[8]; GP(Ob) objs[4]; S48 s; S32 pad3[5]; S32 i5c; };
extern "C" { extern GP(Hud) lbl_804055B0; }
extern "C" void fn_801AE8C8(O* o)
{
    o->s = lbl_804055B0->s;
    o->i5c = 0;
    GP(Ob)* p = o->objs;
    do {
        Ob* x = *p;
        p++;
        if (x) x->A();
    } while (p <= &o->objs[3]);
}
