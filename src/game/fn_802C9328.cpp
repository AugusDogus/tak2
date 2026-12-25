#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x198]; GP(void) vt; };
extern "C" {
extern char lbl_803870D8[];
int CMenuItem_ctor(O* o);
void fn_802D2690(O* o);
}
extern "C" O* fn_802C9328(O* o)
{
    CMenuItem_ctor(o);
    o->vt = lbl_803870D8;
    fn_802D2690(o);
    return o;
}
