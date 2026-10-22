#include "port/types.h"
#include "game/vtab.h"
struct V4 { F32 x, y, z, w; };
struct O { char a[0x32c]; V4 v; S32 i33c; };
extern "C" void fn_8029D2B0(O* o, V4* out, S32* out2)
{
    *out = o->v;
    *out2 = o->i33c;
}
