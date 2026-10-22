#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10();
    virtual void A();
    virtual void B();
};
extern "C" void fn_8017E230(V* p) {
    if (F(int, p, 0x1c)) p->A();
    else {
        F(int, p, 0x1c) = 1;
        p->A();
        p->B();
    }
}
