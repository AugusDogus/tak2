#include "port/types.h"
struct P { char pad[0x14]; S32 v; };
struct O { char pad[0xaa84]; GP(P) p; };
extern "C" int fn_802CF198(O* o)
{
    if (!o->p) return 0;
    return o->p->v;
}
