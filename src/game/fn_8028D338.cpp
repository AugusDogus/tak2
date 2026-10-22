#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x4d0]; S32 tbl[1]; };
extern "C" {
extern S lbl_803D62B4;
void fn_802B7F40(int o, int a);
}
extern "C" void fn_8028D338(int i)
{
    int o = lbl_803D62B4.tbl[i];
    if (o) fn_802B7F40(o, 0);
}
