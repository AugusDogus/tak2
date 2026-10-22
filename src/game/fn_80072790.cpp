#include "port/types.h"
struct Node { GP(char) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x14]; GP(Node) head; };
extern "C" {
extern GP(Actors) lbl_80405778;
int fn_80073868(void*, char*);
}
static inline Node* Next(Node* c)
{
    Actors* a = lbl_80405778;
    if (c) return c->next;
    return a->head;
}
// Size of the actor block in the save record: 0x2c per saved actor, rounded up to 16.
extern "C" int fn_80072790(void* o)
{
    int n = 0;
    for (Node* c = Next(0); c; c = Next(c))
        if (fn_80073868(o, c->obj)) n++;
    int s = n * 0x2c;
    return s + (((s ^ 0xf) + 1) & 0xf);
}
