#include "port/types.h"
struct W { char d[0xc];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void A(int);
};
struct O { char pad[0x5c]; S32 i5c; };
extern "C" void fn_801AD2BC(W* w) { w->A(((O*)w)->i5c); }
