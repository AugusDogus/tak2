#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x3dc=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
struct Actor { char pad[0x8c]; S32 timed; S32 timer; int Dead() { int dead = 0; if (timed && timer <= 0) dead = 1; return dead; } };
struct Node { GP(Actor) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x2c]; GP(Node) head; Node* Next(Node* n) { if (n) return n->next; return head; } };
extern "C" GP(Actors) lbl_80405778;
struct Missile { char pad[0x3dc]; GP(Actor) target; };
// Whether the linked actor (+0x3dc) is still registered and alive.
extern "C" int fn_8007F7A8(Missile* o)
{
    if (!o->target) return 0;
    for (Node* c = lbl_80405778->head; c; c = lbl_80405778->Next(c)) {
        if (c->obj == o->target && !c->obj->Dead()) return 1;
    }
    return 0;
}
