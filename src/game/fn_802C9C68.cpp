#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS5(f4)
    virtual void s37(int a, int b);
};
extern "C" void BaseMenu__SetText(Ov* o, int a)
{
    o->s37(0, a);
}
