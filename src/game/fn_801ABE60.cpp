#include "port/types.h"
struct X { 
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual int A();
};
struct Self { char d[0xa8];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void B(int);
};
struct O { GP(X) x; char pad[8]; S32 c; char pad2[0x98]; };
extern "C" void GameApp__EndCurrentLoop(O* o)
{
    if (o->x) {
        int r = o->x->A();
        o->x = 0;
        if (o->c) r = -1;
        ((Self*)o)->B(r);
    }
}
