#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x3e0]; S32 tbl[1]; };
extern "C" {
extern S lbl_803D62B4;
int fn_80275B34(int o, int);
}
extern "C" int fn_8028E894(int i, int pa4)
{
    return fn_80275B34(lbl_803D62B4.tbl[i], pa4);
}
