#include "port/types.h"
struct W { char d[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void A(int, int, int, int, int);
};
struct O { char pad[0x14]; S32 i14; };
extern "C" void fn_802D2FB0(W* w, int a, int b, int c, int d)
{
    w->A(((O*)w)->i14, a, b, c, d);
}
