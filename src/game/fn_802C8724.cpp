#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x80c]; S32 vmax; S32 vmin; S32 v; };
extern "C" void fn_802C8724(O* o, int x)
{
    int lo = o->vmin;
    o->v = x;
    if (x < lo) o->v = lo;
    if (o->v > o->vmax) o->v = o->vmax;
}
