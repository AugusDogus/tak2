#include "port/types.h"
#include "game/vtab.h"
struct Q {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS3(f2)
    virtual int s19();
};
struct Oo {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS8(f12)
    VS8(f13)
    VS8(f14)
    VS8(f15)
    VS8(f16)
    VS8(f17)
    VS4(f18)
    virtual void s148(int a);
};
extern "C" void fn_802CEB50(char* o) {
    Q* q = *(GP(Q)*)(o + 0xaa84);
    if (q) ((Oo*)o)->s148(q->s19());
}
