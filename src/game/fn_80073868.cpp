#include "port/types.h"
struct TypeId { S32 val; S32 mask; };
struct Actor { S32 id; char pad4[0x8c - 4]; S32 timed; S32 timer; };
extern "C" {
extern TypeId kClass_Pickup[];
int fn_80072810(void*, Actor*);
}
// Whether this pickup-type actor is still live and saved in the current mode.
extern "C" int fn_80073868(void* o, Actor* x)
{
    if ((x->id & kClass_Pickup[0].mask) == kClass_Pickup[0].val) {
        int dead = 0;
        if (x->timed && x->timer <= 0) dead = 1;
        if (!dead && fn_80072810(o, x)) return 1;
    }
    return 0;
}
