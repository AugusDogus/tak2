#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0xbc]; GP(void) vbc; };
extern "C" {
extern S lbl_803DAE68;
void TextureMgr__UnloadAll(int a);
int MemFree(void* p);
}
extern "C" void fn_802B77B8(void)
{
    S* s = &lbl_803DAE68;
    if (s->vbc) {
        TextureMgr__UnloadAll(1);
        MemFree(s->vbc);
    }
}
