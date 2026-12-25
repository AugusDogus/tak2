#include "port/types.h"
struct Sprite { char pad[0x18]; U16 index, serial; char pad1c[0x78]; };   // 0x94
struct Batch { S32 x0; GP(Sprite) base; char pool[0x28]; U16 serial; };
extern "C" {
extern Batch lbl_803D6F84;
Sprite* fn_801B79A8(char*);              // pool alloc
}
// Allocate a sprite; its handle is (index << 16) | serial, never 0.
extern "C" Sprite* EffectHandle__AllocateEntry(void)
{
    Sprite* s = fn_801B79A8(lbl_803D6F84.pool);
    if (!s) return 0;
    Batch* b = &lbl_803D6F84;
    s->index = s - b->base;
    s->serial = b->serial++;
    if (!*(S32*)&s->index) s->serial = b->serial++;
    return s;
}
