#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct O { char a[0x30]; V v; };
extern "C" { void fn_8020F814(O* o, void* p); }
extern "C" void Matrix__DecomposeRotTrans(O* o, char* p)
{
    fn_8020F814(o, p);
    V* d = (V*)(p + 0x10);
    d->x = o->v.x;
    d->y = o->v.y;
    d->z = o->v.z;
}
