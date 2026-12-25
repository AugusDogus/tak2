#include "port/types.h"
#include "game/vtab.h"
struct V { S32 x, y, z; };
struct R { V a; V b; S32 c; };
extern "C" {
extern U32 lbl_804058BC;
extern R lbl_803DA6B4[];
}
extern "C" void DebugDraw__QueueLine(V* a, V* b, S32* c)
{
    if (lbl_804058BC > 0x1f) return;
    R* r = &lbl_803DA6B4[lbl_804058BC++];
    r->a = *a;
    r->b = *b;
    r->c = *c;
}
