#include "port/types.h"
#include "game/vtab.h"
struct X { virtual ~X(); };
struct OoB {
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
    VS3(f13)
    virtual void s107();
    VS8(f14)
    VS8(f15)
    VS5(f16)
    virtual void s129(int a);
};
struct Oo2 : OoB { char pad[0x1d0 - 0x19c]; S32 d0; char pad2[0x1e8 - 0x1d4]; GP(X) e8; };
extern "C" void fn_802D83EC(Oo2* o, X* v) {
    if (o->d0 == 1) o->s129(1);
    o->s107();
    if (o->e8) delete o->e8;
    o->e8 = v;
}
