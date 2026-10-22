#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS7(f3)
    virtual void s31();
};
struct O : Ov { char a[0x6a40]; S32 v6a54; };
extern "C" void fn_802CD5C4(O* o, int v)
{
    o->v6a54 = v;
    o->s31();
}
