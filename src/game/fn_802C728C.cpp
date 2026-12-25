#include "port/types.h"
struct W { char d[0x2c];
    virtual void s0();
    virtual void s1();
    virtual void B(float);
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
    virtual void s28();
    virtual void s29();
    virtual int A();
};
struct O { char pad[0x10]; unsigned char b10; char pad1[0xb]; GP(O) lnk; S32 i20; };
extern "C" { extern GP(O) lbl_80405920; extern F32 lbl_80384FAC[]; }
extern "C" void UiAnimator__Start(W* w, int flag)
{
    O* o = (O*)w;
    if (o->i20) {
        if (w->A()) {
            O* h = lbl_80405920;
            o->lnk = h;
            lbl_80405920 = o;
            if (h == o) return;
        }
        int b = o->b10 & ~2;
        o->b10 = b | 1;
        if (flag) o->b10 = b | 3;
        w->B(lbl_80384FAC[0]);
    }
}
