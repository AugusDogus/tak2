#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0xbc]; GP(void) vbc; };
extern "C" {
extern S lbl_803DAE68;
void fn_802B7750(int a);
void fn_801BAC74(void* p);
}
extern "C" void fn_802B77B8(void)
{
    S* s = &lbl_803DAE68;
    if (s->vbc) {
        fn_802B7750(1);
        fn_801BAC74(s->vbc);
    }
}
