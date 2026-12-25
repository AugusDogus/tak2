#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x14]; GP(void) v14; };
extern "C" {
extern GP(N) lbl_80405910;
extern GP(void) lbl_803DAFD8[];
void DebugWindowGroup__Activate(void* n);
}
extern "C" void fn_802C5A5C(void)
{
    void* p = lbl_80405910;
    if (p) {
        p = lbl_80405910->v14;
        if (!p) p = lbl_803DAFD8[0];
    } else {
        p = lbl_803DAFD8[0];
    }
    DebugWindowGroup__Activate(p);
}
