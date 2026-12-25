#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x3e0]; S32 tbl[1]; };
extern "C" {
extern S gParticleSystem;
int dblGetItem(int o, int);
}
extern "C" int fn_8028E894(int i, int pa4)
{
    return dblGetItem(gParticleSystem.tbl[i], pa4);
}
