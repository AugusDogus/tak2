#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x18]; U32 id; U8 b; char c[0x77]; };
extern "C" { extern GP(Ent) gEzInstances[]; }
extern "C" int fn_8029F8BC(unsigned h, int v)
{
    Ent* e = &gEzInstances[0][h >> 16];
    if (e->id != h) return 0;
    e->b = v;
    return 1;
}
