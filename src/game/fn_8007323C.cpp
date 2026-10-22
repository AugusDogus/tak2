#include "port/types.h"
struct Node { GP(char) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x14]; GP(Node) head; };
extern "C" {
extern GP(Actors) lbl_80405778;
extern char lbl_80353D64[];
void fn_8023AF58(char*, float);
void fn_80074810(void*, char*, char*);
}
static inline Node* Next(Node* c)
{
    Actors* a = lbl_80405778;
    if (c) return c->next;
    return a->head;
}
// Delete every environment actor without save flags (owns its literal).
extern "C" void fn_8007323C(void* o)
{
    for (Node* c = Next(0); c; c = Next(c)) {
        char* x = c->obj;
        if (!(*(U32*)(x + 0x108) & 0x70000000)) {
            fn_8023AF58(x, 0.0f);
            fn_80074810(o, lbl_80353D64, x);
        }
    }
}
