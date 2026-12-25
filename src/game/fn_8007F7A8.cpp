#include "port/types.h"
struct Actor { char pad[0x8c]; S32 timed; S32 timer; int Dead() { int dead = 0; if (timed && timer <= 0) dead = 1; return dead; } };
struct Node { GP(Actor) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x2c]; GP(Node) head; Node* Next(Node* n) { if (n) return n->next; return head; } };
extern "C" GP(Actors) gActorMgr;
struct Missile { char pad[0x3dc]; GP(Actor) target; };
// Whether the linked actor (+0x3dc) is still registered and alive.
extern "C" int fn_8007F7A8(Missile* o)
{
    if (!o->target) return 0;
    for (Node* c = gActorMgr->head; c; c = gActorMgr->Next(c)) {
        if (c->obj == o->target && !c->obj->Dead()) return 1;
    }
    return 0;
}
