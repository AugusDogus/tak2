#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct Sub { char d[0x8];
    virtual void s0();
    virtual void s1();
    virtual float A(float);
};
struct Ct { char d[0x60];
    virtual ~Ct();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual unsigned N();
};
struct Out { char d[0x28];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void A(float);
};
struct O { GP(Ct) c; char pad[0x44]; F32 f48, f4c; S32 mode; char s54[0x14]; char s68[0x14]; char pad2[0x80 - 0x7c]; GP(Out) out; };
extern "C" {
extern F32 lbl_80381B28[];
}
static inline float Eval(char* s, unsigned cnt)   // unsigned: the original converts it with the unsigned magic double
{
    float t = (float)cnt;
    float f4 = *(F32*)(s + 4);
    float a = ((Sub*)s)->A(t * lbl_80381B28[0] - f4);
    return *(F32*)s * a;
}
extern "C" void fn_80260B6C(O* o)
{
    float f31 = o->f48 * o->f4c;
    if (o->mode == 0) {
        f31 = f31 * Eval(o->s54, o->c->N());
    } else if (o->mode == 1) {
        f31 = f31 * Eval(o->s68, o->c->N());
    }
    if (o->out) o->out->A(f31);
}
