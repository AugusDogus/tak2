#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x198];
    VS8(f0)
    VS3(f1)
    virtual void s11(int a, int b, int c, int d, int e);
};
extern "C" void fn_802D2D98(Ov* o)
{
    o->s11(0, 0, 0, 1, 1);
}
