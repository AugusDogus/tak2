#include "port/types.h"
#include "game/vtab.h"
struct Cv {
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
};
struct Ch : Cv { char e[0x50]; };
struct O { char a[0x5c80]; Ch ch[3]; };
extern "C" void fn_802D0D84(O* o, int i, float a, float f)
{
    o->ch[i].s118();
    o->ch[i].s120(f);
}
