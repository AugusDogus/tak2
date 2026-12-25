#include "port/types.h"
#include "game/vtab.h"
struct E { char a[0x5c]; };
struct O { GP(void) vt; S32 v4; GP(E) e; };
extern "C" { extern char lbl_80384BC0[]; }
extern "C" void CollisionVolumeSet__Destroy(O* o, int flag)
{
    o->vt = lbl_80384BC0;
    if (o->e) delete[] o->e;
    if (flag & 1) delete o;
}
