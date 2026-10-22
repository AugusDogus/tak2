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
struct Pr { S32 a, b; };
struct O : Ov { char a[0x84]; S32 v98; char b[0xc]; Pr va8; };
extern "C" void fn_802C9AC0(O* o, int a, Pr p)
{
    Pr t = p;
    o->s32();
    o->v98 = a;
    o->va8 = t;
}
