#include "port/types.h"
#include "game/vtab.h"
struct E { char a[8]; U16 v; char b[6]; };
extern "C" {
extern S32 lbl_803D6FAC[];
E* fn_802B7F54(int h);
}
extern "C" int fn_8029FEEC(int i)
{
    E* e = fn_802B7F54(lbl_803D6FAC[0]);
    return e[i].v;
}
