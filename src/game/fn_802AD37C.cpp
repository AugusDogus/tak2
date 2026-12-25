#include "port/types.h"
#include "game/vtab.h"
struct P { char a[0x18]; S32 v18; };
struct O { char a[0xc8]; GP(O) c8; char b[4]; GP(P) p0d0; char c[8]; U32 dc; };
extern "C" {
void fn_802AD8FC(O* o);
void Bone__MarkHierarchyDirty(O* o);
}
extern "C" void Bone__SetHidden(O* o, int on)
{
    if (!o) return;
    int v = 0;
    if (on) v = 0x20;
    if (*(unsigned char*)&o->dc == v) return;
    *(unsigned char*)&o->dc = v;
    if (v == 0x20) fn_802AD8FC(o);
    if (!(o->dc & 0x800000)) {
        O* c = o->c8;
        o->dc = o->dc | 0x800000;
        if (c) Bone__MarkHierarchyDirty(c);
    }
    o->p0d0->v18 = 1;
}
