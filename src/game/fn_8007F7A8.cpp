#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x3dc=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
struct Node { GP(char) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x2c]; GP(Node) head; };
extern "C" Actors* lbl_80405778;
struct Actor { char pad[0x8c]; S32 timed; S32 timer; };
static inline Node* Next(Node* c)
{
    Actors* a = lbl_80405778;
    if (c) return c->next;
    return a->head;
}
// Whether the linked actor (+0x3dc) is still registered and alive.
extern "C" int fn_8007F7A8(char* o)
{
    char* t = *(GP(char)*)(o + 0x3dc);
    if (!t) return 0;
    for (Node* c = Next(0); c; c = Next(c)) {
        Actor* x = (Actor*)c->obj;
        if ((char*)x == t) {
            int dead = 0;
            if (x->timed && x->timer <= 0) dead = 1;
            if (!dead) return 1;
        }
    }
    return 0;
}
