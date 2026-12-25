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
    VS1(f6)
    virtual void s49(int a);
};
struct Ch : Cv { char e[0x50]; };
struct O { char a[0x19c]; GP(Ch) p19c; S32 n; };
extern "C" void fn_802D958C(O* o, int k)
{
    for (int i = 0; i < o->n; i++) o->p19c[i].s49(k + 1);
}
