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
    virtual void s8();
    virtual void A();
};
struct O { char pad[8]; GP(Ob) objs[4]; char pad2[0x40]; S32 i58; S32 i5c; };
extern "C" {
void PADControlAllMotors(void*);
void PADReset(unsigned);
}
extern "C" void fn_801AE978(O* o)
{
    if (o->i58) PADControlAllMotors((char*)o + 0x48);
    if (o->i5c) PADReset(o->i5c);
    GP(Ob)* p = o->objs;
    do {
        Ob* x = *p;
        p++;
        if (x) x->A();
    } while (p <= &o->objs[3]);
}
