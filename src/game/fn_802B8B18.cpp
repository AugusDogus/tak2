#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0xb8]; S32 vb8; };
extern "C" {
extern S lbl_803DAE68;
void TextureMgr__UnloadAll(int a);
void fn_802B7720(void);
}
extern "C" void fn_802B8B18(void)
{
    S* s = &lbl_803DAE68;
    if (s->vb8) {
        TextureMgr__UnloadAll(0);
        fn_802B7720();
        s->vb8 = 0;
    }
}
