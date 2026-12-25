#include "port/types.h"
#include "game/vtab.h"
struct O { char a[6]; S16 h6; };
extern "C" short Animation__ApplyRate(O* o, int v)
{
    int r = (v * o->h6) >> 8;
    if (r > 0x7fff) r = 0x7fff;
    if (r < -0x8000) r = -0x8000;
    return r;
}
