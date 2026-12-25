#include "port/types.h"
#include "game/array.h"
struct X { char d[0xc];
    virtual void s0();
    virtual int A(int);
};
struct W { char d[0x60];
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
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual X* A();
    virtual void s40();
    virtual void B(X*);
};
struct Fl { U16 pad; U16 flags; };
struct O { Array<GP(void)>* arr; };
extern "C" int SoundDriver__LoadBankFromImage(W* w, int a, Fl* fl, GP(void)* out)
{
    fl->flags |= 1;
    X* x = w->A();
    if (!x) return 0;
    if (!x->A(a)) {
        *(S32*)((char*)x + 4) = 1;
        w->B(x);
        return 0;
    }
    ((O*)w)->arr->Add((void*)x);
    *out = x;
    return 1;
}
