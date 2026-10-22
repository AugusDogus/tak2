#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x40]; S32 v40; S32 v44; S32 v48; };
extern "C" {
extern S lbl_803DAE68;
int fn_802B7EE4(void);
}
extern "C" void fn_802B8288(void)
{
    int r = fn_802B7EE4();
    S* s = &lbl_803DAE68;
    int v = s->v40;
    s->v48 = r;
    s->v44 = v;
}
