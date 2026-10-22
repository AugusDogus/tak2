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
    VS8(f13)
    VS6(f14)
    virtual void s118();
    VS1(f15)
    virtual void s120(float f);
    VS3(f16)
    virtual void s124(float f);
    VS1(f17)
    virtual void s126(float f);
};
extern "C" void fn_802D89C8(Ov* o, float a, float b, float c, float d)
{
    o->s118();
    o->s120(b);
    o->s124(c);
    o->s126(d);
}
