#include "port/types.h"
struct Model { S32 a, b; };
struct Obj { char pad[0x1a8]; Model slots[3]; S32 state[3]; };
extern "C" {
void fn_8023D5A0(void* o, Obj* p, int i);
void fn_80275DF0(Obj* p);
}
// Resets the three slots, running the update for the occupied ones, then reselects slot 0.
extern "C" void fn_8023D6B0(void* o, Obj* p)
{
    for (int i = 0; i < 3; i++) {
        if (p->slots[i].a || p->slots[i].b) {
            fn_8023D5A0(o, p, i);
            fn_80275DF0(p);
        }
        p->slots[i].a = 0;
        p->slots[i].b = 0;
        p->state[i] = 0;
    }
    fn_8023D5A0(o, p, 0);
}
