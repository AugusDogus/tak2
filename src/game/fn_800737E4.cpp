#include "port/types.h"
struct Node { GP(char) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x14]; GP(Node) head; };
struct Actor { char pad[0x8c]; S32 timed; S32 timer; char pad94[0x108 - 0x94]; S32 key; };
extern "C" Actors* lbl_80405778;
struct Rec { char pad[0x3c]; GP(Actor) found; };
static inline Node* Next(Node* c)
{
    Actors* a = lbl_80405778;
    if (c) return c->next;
    return a->head;
}
// Find a live actor with this key (not an expired timed one); leaves it in o->found.
extern "C" int fn_800737E4(Rec* o, int key)
{
    o->found = 0;
    for (Node* c = Next(0); c; c = Next(c)) {
        Actor* x = (Actor*)c->obj;
        o->found = x;
        if (x && x->key == key) {
            int dead = 0;
            if (x->timed && x->timer <= 0) dead = 1;
            if (!dead) return 1;
        }
    }
    return 0;
}
