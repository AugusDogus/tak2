#include "port/types.h"
#include "game/vtab.h"
struct W { S32 x, y, z; };
struct Q { char a[0x94]; W v; };
struct O { char a[0xd8]; GP(Q) q; };
extern "C" void fn_802AF75C(O* o, W* out)
{
    if (!o) return;
    *out = o->q->v;
}
