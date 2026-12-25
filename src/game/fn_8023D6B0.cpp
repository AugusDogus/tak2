#include "port/types.h"
struct Model { S32 a, b; };
struct Obj { char pad[0x1a8]; Model slots[3]; S32 state[3]; };
extern "C" {
void CActor__SelectModelSlot(void* o, Obj* p, int i);
void RenderInstance__ReleaseRuntimeData(Obj* p);
}
// Resets the three slots, running the update for the occupied ones, then reselects slot 0.
extern "C" int fn_8023D6B0(void* o, Obj* p)
{
    for (int i = 0; i < 3; i++) {
        if (p->slots[i].a || p->slots[i].b) {
            CActor__SelectModelSlot(o, p, i);
            RenderInstance__ReleaseRuntimeData(p);
        }
        p->slots[i].a = 0;
        p->slots[i].b = 0;
        p->state[i] = 0;
    }
    CActor__SelectModelSlot(o, p, 0);
}
