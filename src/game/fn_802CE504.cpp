#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS8(f12)
    VS7(f13)
    virtual void s111();
};
extern "C" int fn_80273AA0(int a, int b, int c);
extern "C" void fn_802CE504(Ov* o, int a)
{
    o->s111();
    int r = fn_80273AA0(a, 0, 0);
    *(S32*)((char*)o + 0x10000 - 0x5500) = r;
}
