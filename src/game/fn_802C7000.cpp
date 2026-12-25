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
    virtual void A();
};
struct Nd { S32 pad; GP(Nd) c4; };
struct O { char pad[4]; F32 f4, f8, fc; char pad1[4]; S32 i14, i18, i1c; GP(Nd) n20; };
extern "C" {
extern F32 lbl_80384FA4[];
void UiKeyframe__Destroy(void*, int);
}
extern "C" void UiAnimator__ClearKeys(O* o)
{
    ((W*)o)->A();
    if (o->n20) {
        while (o->n20->c4) UiKeyframe__Destroy(o->n20->c4, 3);
        if (o->n20) UiKeyframe__Destroy(o->n20, 3);
        o->n20 = 0;
        o->i14 = 0;
        o->i18 = 0;
    }
    float f = lbl_80384FA4[0];
    o->f4 = f;
    o->fc = f;
    o->f8 = f;
}
