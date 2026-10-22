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
    virtual void B();
    virtual void A();
};
struct Nd { char pad[4]; GP(Nd) first; };
struct Ch : W { };
extern "C" void fn_802D2D10(W* w)
{
    w->A();
    if (*(S32*)((char*)w + 0x194) == 0) {
        W* c = *(GP(W)*)((char*)w + 4);
        while (c) {
            c->B();
            c = *(GP(W)*)((char*)c + 8);
        }
        *(S32*)((char*)w + 0x194) = 1;
    }
}
