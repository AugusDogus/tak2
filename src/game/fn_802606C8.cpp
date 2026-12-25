#include "port/types.h"
struct Cl { char d[0x60];
    virtual ~Cl();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual unsigned T();
};
struct X { char d[0x28];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual int A();
    virtual int B();
};
struct O {
    GP(Cl) clk; char pad[0x4c]; S32 mode; char sub54[0x14]; char sub68[0x14]; char pad2[0x80 - 0x7c];
    GP(X) x; S32 i84; S32 i88; U32 i8c; GFN(void, cb, (int, X*)); S32 pad94; S32 i98; S32 i9c;
};
extern "C" {
extern F32 lbl_80381B18[];
extern F32 lbl_80381B1C[];
void fn_80261038(O*);
int fn_80260CC8(O*);
void fn_80260B6C(O*);
}
static inline bool Late(char* sub, unsigned t)
{
    float f = (float)t * lbl_80381B18[0] - *(F32*)(sub + 4);
    f = f - *(F32*)(sub + 0x10);
    return f > lbl_80381B1C[0];
}
extern "C" void StreamQueue__Update(O* o)
{
    if (o->cb) {
        int z = o->i9c;
        if (z == 0) {
            if (o->x) {
                if (o->x->B() >= 0) {
                    o->cb(o->i98, o->x);
                    o->cb = 0;
                    o->i9c = 1;
                }
            }
        }
    }
    if (o->i84 == 0) {
        if (o->i88 > 0) {
            o->i88 = o->i88 - 1;
        } else {
            if (o->clk->T() < o->i8c) return;
            if ((o->x && !o->x->A()) || (o->mode == 1 && Late(o->sub68, o->clk->T()))) fn_80261038(o);
            if (o->x == 0) {
                o->i8c = fn_80260CC8(o);
            } else {
                if (o->mode != 2) fn_80260B6C(o);
                if (o->mode == 0) {
                    if (Late(o->sub54, o->clk->T())) o->mode = 2;
                }
                unsigned t = o->clk->T();
                unsigned v = t + 0x1e;
                if (o->mode == 2) v = t + 0x64;
                o->i8c = v;
            }
        }
    }
}
