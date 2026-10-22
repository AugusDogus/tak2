#include "port/types.h"
#include "game/vtab.h"
struct Cv {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS3(f3)
    virtual void s27(float a, float b);
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS8(f12)
    VS1(f13)
    virtual void s101(int a, int b, int c);
};
struct Ch : Cv { char e[0x3a4]; };
struct O { char a[0x6be0]; Ch ch[4]; };
extern "C" { extern F32 lbl_80385310[]; }
extern "C" void fn_802D0F08(O* o, int i, int a, int b, int c)
{
    o->ch[i].s101(a, b, c);
    o->ch[i].s27(lbl_80385310[0], lbl_80385310[0]);
}
