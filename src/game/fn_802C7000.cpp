// ppcdiff-plain: off the child loop ends when fn_802C6854 unlinks the child from n20->c4; the stub does not, so unsteered runs never end
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000020=0x82000000,0x82000004=0x82000100 PPC_AFTER=fn_802C6854#1:0x82000004+0=0x82000200;fn_802C6854#2:0x82000004+0=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000020=0x82000000,0x82000004=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000020=0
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
void fn_802C6854(void*, int);
}
extern "C" void fn_802C7000(O* o)
{
    ((W*)o)->A();
    if (o->n20) {
        while (o->n20->c4) fn_802C6854(o->n20->c4, 3);
        if (o->n20) fn_802C6854(o->n20, 3);
        o->n20 = 0;
        o->i14 = 0;
        o->i18 = 0;
    }
    float f = lbl_80384FA4[0];
    o->f4 = f;
    o->fc = f;
    o->f8 = f;
}
