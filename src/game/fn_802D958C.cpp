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
    int i = 0;
    if (i >= o->n) return;
    int off = 0;
    do {
        Ch* c = (Ch*)((char*)o->p19c + off);
        i++;
        off += 0x1ec;
        c->s49(k + 1);
    } while (i < o->n);
}
