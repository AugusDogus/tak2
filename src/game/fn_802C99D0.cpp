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
struct O : Ov { char a[0x90]; S32 va4; };
extern "C" void BaseMenu__SetFunction(O* o, int x)
{
    o->s32();
    o->va4 = x;
}
