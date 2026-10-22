#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xf4]; S32 vf4; };
extern "C" int fn_802E83C8(int u, O* o)
{
    if (!o) return 0;
    o->vf4 = 0;
    return 1;
}
