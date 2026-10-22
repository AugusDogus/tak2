#include "port/types.h"
#include "game/vtab.h"
struct W { S32 x, y, z; };
struct O { S32 v0; GP(void) v4; W v8; F32 f14; };
extern "C" { extern char lbl_80384C60[]; }
extern "C" O* fn_802C3DA8(O* o, int a, W* v, float f)
{
    o->v0 = a;
    o->v4 = lbl_80384C60;
    o->v8 = *v;
    o->f14 = f;
    return o;
}
