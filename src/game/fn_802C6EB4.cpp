#include "port/types.h"
struct W { char d[0x2c];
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
    virtual void A(float);
};
struct O { char pad[0xc]; F32 f; };
extern "C" void UiAnimator__AppendKey(W* w, float f) { w->A(((O*)w)->f + f); }
