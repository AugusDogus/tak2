#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x390]; S32 tbl[1]; };
extern "C" {
extern S gParticleSystem;
int dblGetItem(int o, int);
}
extern "C" int fn_8028E860(int i, int pa4)
{
    return dblGetItem(gParticleSystem.tbl[i], pa4);
}
