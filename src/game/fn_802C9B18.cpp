#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x98]; S32 v98; S32 v9c; S32 va0; S32 va4; S32 va8; S32 vac; S32 vb0; S32 vb4; S32 vb8; S32 vbc; };
extern "C" void fn_802C9B18(O* o)
{
    int z0 = 0;
    int z1 = 0;
    int z2 = 0;
    o->vbc = z1;
    o->vb0 = z0;
    o->vb4 = z2;
    o->v98 = z1;
    o->v9c = z1;
    o->va0 = z1;
    o->va4 = z1;
    o->va8 = z0;
    o->vac = z2;
    o->vb8 = z1;
}
