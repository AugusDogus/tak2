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
    VS5(f7)
    virtual void s61(int a, int b, int c, int d);
};
struct Ch : Cv { char e[0x50]; };
struct O { char a[0x5c80]; Ch ch[3]; };
extern "C" void fn_802D0E44(O* o, int i, int a, int b, int c, int d)
{
    o->ch[i].s61(a, b, c, d);
}
