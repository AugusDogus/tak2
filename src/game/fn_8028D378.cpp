#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x4d0]; S32 tbl[1]; };
extern "C" {
extern S gParticleSystem;
void fn_802B7F34(int o, int a);
}
extern "C" void fn_8028D378(int i)
{
    int o = gParticleSystem.tbl[i];
    if (o) fn_802B7F34(o, 0);
}
