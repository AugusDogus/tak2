#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x198]; GP(void) vt; };
extern "C" {
extern char lbl_80386D98[];
void DebugMenu__dtor(void* p, int a);
void CTextItem_dtor(void* p, int a);
void fn_802C788C(void* p, int a);
int fn_802C936C(void* o, int a);
}
extern "C" int fn_802C93A0(O* o, int a)
{
    o->vt = lbl_80386D98;
    DebugMenu__dtor((char*)o + 0x43c4, 2);
    CTextItem_dtor((char*)o + 0x41d8, 2);
    fn_802C788C((char*)o + 0x19c, 2);
    return fn_802C936C(o, a);
}
