#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0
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
    virtual void s28();
    virtual int A();
};
struct O { char pad[0x10]; char b10; char pad1[0xb]; GP(O) next; };
extern "C" { extern GP(O) lbl_80405920; }
extern "C" void fn_802C7338(O* o)
{
    if (((W*)o)->A()) {
        if (lbl_80405920 == o) {
            lbl_80405920 = o->next;
        } else {
            O* p = lbl_80405920;
            for (;;) {
                O* nx = p->next;
                if (!nx) break;
                if (nx == o) {
                    p->next = o->next;
                    break;
                }
                p = nx;
            }
        }
        o->b10 &= ~1;
    }
}
