#include "port/types.h"
struct N { S32 id; char pad[8]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { char pad[0x14]; L l; };
extern "C" void Water__RemoveInteractingActor(O* o, int id) {
    if (id) {
        N* n = o->l.head;
        N* h = n;
        if (n) {
            do {
                if (n->id == id) {
                    L* l = &o->l;
                    if (h == n) l->head = n->next;
                    else n->prev->next = n->next;
                    if (l->tail == n) l->tail = n->prev;
                    else n->next->prev = n->prev;
                    n->prev = 0;
                    n->next = 0;
                    l->count = l->count - 1;
                    delete n;
                    return;
                }
                n = n->next;
            } while (n);
        }
    }
}
