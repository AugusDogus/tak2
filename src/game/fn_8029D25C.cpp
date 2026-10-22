#include "port/types.h"
#include "game/vtab.h"
struct V4 { F32 x, y, z, w; };
struct O { char a[0x32c]; V4 v; S32 i33c; S32 f340; };
extern "C" { extern F32 lbl_80383F24[]; }
extern "C" void fn_8029D25C(O* o, V4* p, int v)
{
    o->v = *p;
    o->i33c = v;
    float k = lbl_80383F24[0];
    o->f340 = p->w != k;
}
