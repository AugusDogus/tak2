#include "port/types.h"
#include "game/vtab.h"
struct O {
    char d[0x8];
    VS2(f0)
    virtual void s2(int r);
    VS7(f1)
    virtual int s10();
};
extern "C" void EzString__ShrinkToFit(O* o)
{
    o->s2(o->s10());
}
