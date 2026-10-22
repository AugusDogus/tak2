#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xf4]; S32 vf4; };
extern "C" int fn_802E83E8(int u, O* o)
{
    int r = 1;
    if (!o) return r;
    return o->vf4;
}
