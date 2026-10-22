#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; S32 v4; S32 v8; S32 vc; };
extern "C" void fn_802A52D0(O* o)
{
    o->vc = 1;
    o->v4 = o->v0;
}
