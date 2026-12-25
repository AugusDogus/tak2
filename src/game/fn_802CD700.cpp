#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x198]; GP(void) vt; };
extern "C" {
extern char lbl_80386820[];
void fn_802D9C94(void* p, int a);
void CMenuItem_dtor(void* o, int a);
}
extern "C" void fn_802CD700(O* o, int a)
{
    o->vt = lbl_80386820;
    fn_802D9C94((char*)o + 0x2f10, 2);
    fn_802D9C94((char*)o + 0x1a0, 2);
    CMenuItem_dtor(o, a);
}
