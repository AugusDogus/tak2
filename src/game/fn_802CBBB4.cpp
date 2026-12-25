#include "port/types.h"
#include "game/vtab.h"
struct Bp {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS6(f4)
    virtual int s38(int a);
    VS8(f5)
    VS3(f6)
    virtual void s50();
};
struct Ov {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS4(f5)
    virtual void s44();
    virtual void s45();
    VS8(f6)
    virtual Bp* s54();
};
struct O : Ov { char a[0xac]; S32 vc0; };
extern "C" void BaseMenu__Confirm(Ov* o);
extern "C" void DebugMenu__Confirm(O* o)
{
    Bp* p = o->s54();
    if (p) {
        if (p->s38(1)) {
            o->vc0 = o->vc0 ^ 1;
            return;
        }
    }
    BaseMenu__Confirm(o);
}
