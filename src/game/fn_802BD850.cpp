#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; S32 v4; S32 v8; S32 vc; S32 v10; S32 v14; GP(void) v18; };
extern "C" { extern char lbl_803849F8[]; }
extern "C" O* ProcModel__Construct(O* o)
{
    o->v18 = lbl_803849F8;
    o->v14 = 0;
    o->v0 = 0;
    o->v4 = 0;
    o->v8 = 0;
    o->v10 = -1;
    return o;
}
