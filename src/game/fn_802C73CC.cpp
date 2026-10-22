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
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void A(float);
};
struct O { char pad[0x14]; S32 i14; S32 i18; };
extern "C" { extern F32 lbl_80384FB0[]; }
extern "C" void fn_802C73CC(W* w)
{
    ((O*)w)->i14 = 0;
    ((O*)w)->i18 = 0;
    w->A(lbl_80384FB0[0]);
}
