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
extern "C" void BaseMenu__Confirm(Ov* o)
{
    Bp* p = o->s54();
    if (p) p->s50();
    o->s45();
}
