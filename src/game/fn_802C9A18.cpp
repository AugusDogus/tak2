#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    virtual void s32();
};
struct O : Ov { char a[0x88]; S32 v9c; S32 va0; };
extern "C" void BaseMenu__SetFunctionWithArg(O* o, int a, int b)
{
    o->s32();
    o->va0 = a;
    o->v9c = b;
}
