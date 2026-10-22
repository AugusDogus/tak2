#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; S32 v4; GP(void) v8; };
extern "C" { extern char lbl_803855A8[]; }
extern "C" O* fn_802D96B4(O* o)
{
    o->v8 = lbl_803855A8;
    o->v4 = 0;
    return o;
}
