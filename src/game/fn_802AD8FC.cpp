#include "port/types.h"
#include "game/vtab.h"
struct P { char a[0x18]; S32 v18; };
struct O { char a[0x40]; F32 m[16]; char b[0x48]; GP(O) c8; char c[4]; GP(P) p0d0; char d[8]; U32 dc; };
extern "C" {
extern F32 lbl_80384324[], lbl_80384328[];
void Bone__MarkHierarchyDirty(O* o);
}
extern "C" void fn_802AD8FC(O* o)
{
    if (!o) return;
    if (o->dc & 0x400000) return;
    float one = lbl_80384324[0];
    F32* d = o->m;
    d[0] = one;
    float zero = lbl_80384328[0];
    
    
    d[1] = zero;
    d[2] = zero;
    d[3] = zero;
    d[4] = zero;
    d[5] = one;
    d[6] = zero;
    d[7] = zero;
    d[8] = zero;
    d[9] = zero;
    d[10] = one; d[15] = one;
    d[11] = zero;
    d[12] = zero;
    d[13] = zero; d[14] = zero;
    unsigned f = o->dc;
    o->dc = f | 0x400000;
    if (!((f | 0x400000) & 0x800000)) {
        O* c = o->c8;
        o->dc = f | 0xc00000;
        if (c) Bone__MarkHierarchyDirty(c);
    }
    o->p0d0->v18 = 1;
}
