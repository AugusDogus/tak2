#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS4(f5)
    virtual void s44();
};
extern "C" void fn_802CA1D8(Ov* o)
{
    o->s44();
}
