#include "port/types.h"
#include "game/vtab.h"
struct O { GP(void) vt; char a[4]; };
extern "C" {
extern char lbl_80389A38[];
void fn_802C68FC(void* p, int a);
}
extern "C" void fn_802DC0F8(O* o, int flag)
{
    fn_802C68FC((char*)o + 4, 2);
    o->vt = lbl_80389A38;
    if (flag & 1) delete o;
}
