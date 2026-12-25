#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc8]; GP(O) c8; GP(O) cc; char b[0xc]; U32 dc; };
extern "C" void Bone__MarkHierarchyDirty(O* o)
{
    if (!(o->dc & 0x800000)) {
        O* c = o->c8;
        o->dc = o->dc | 0x800000;
        if (c) Bone__MarkHierarchyDirty(c);
    }
    if (o->cc) Bone__MarkHierarchyDirty(o->cc);
}
