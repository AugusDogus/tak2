#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Self { char d[0xe8];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void A(int);
};
struct Ar { char pad[0x48]; S32 a[4]; char pad2[0x10 - 0x10]; };
struct Y { char pad[0x48]; S32 a[4]; S32 i58; };
struct O { char pad[0x44ec]; S32 i44ec; GP(Y) y; S32 padz; U32 i44f8; U32 i44fc; S32 i4500; S32 i4504; };
extern "C" { extern U32 lbl_80405658; }
static inline void Inline1(O* o, Y* y) { int t2 = 1; o->i4504 = t2; y->a[o->i44ec] = t2; y->i58 = 1; }
static inline S32& Inline2(S32* a, const S32& b) { return a[b]; }
extern "C" void fn_801AE648(O* o)
{
    if (o->i44f8 != 0 && o->i44f8 <= lbl_80405658) {
        ((Self*)o)->A(1);
        o->i44f8 = 0;
    }
    int r8 = o->i4500;
    if (r8 == 0) {
        if (o->i4504 != 0) {
            Y* y = o->y;
            o->i4504 = r8;
            Inline2(y->a, o->i44ec) = r8;
            y->i58 = 1;
        }
    } else {
        o->i44fc = o->i44fc + r8;
        if (o->i44fc > 0xffff) {
            O* p1 = o; p1->i44fc = 0;
            if (o->i4504 != 1) {
                
                Inline1(p1, p1->y);
            }
        }
    }
}
