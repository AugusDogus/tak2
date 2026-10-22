#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS2(f7)
    virtual void s58();
};
struct O : Ov { char a[0x43c]; S32 v450; S32 v454; };
extern "C" int fn_80273AA0(int a, int b, int c);
extern "C" int fn_802CA594(O* o, int a)
{
    o->s58();
    int r = fn_80273AA0(a, 0, 0);
    o->v454 = r;
    if (r) o->v450 = r;
    return o->v454;
}
