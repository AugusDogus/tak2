#include "port/types.h"
#include "game/vtab.h"
struct Cv {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS7(f3)
    virtual void s31(float a, float b, float c, float d);
};
struct Ch : Cv { char e[0x50]; };
struct O { char a[0x19c]; GP(Ch) p19c; S32 n; };
extern "C" void fn_802D9604(O* o, float a, float b, float c, float d)
{
    int i = 0;
    if (i >= o->n) return;
    int off = 0;
    do {
        char* t = (char*)off;
        t += (int)o->p19c;
        Ch* ch = (Ch*)t;
        i++;
        off += 0x1ec;
        ch->s31(a, b, c, d);
    } while (i < o->n);
}
