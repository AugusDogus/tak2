#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x18]; U32 id; char b[4]; S32 v; char c[112]; };
extern "C" { extern GP(Ent) gEzInstances[]; }
extern "C" int fn_8029F7FC(unsigned h)
{
    Ent* e = &gEzInstances[0][h >> 16];
    if (e->id != h) return -1;
    return e->v;
}
