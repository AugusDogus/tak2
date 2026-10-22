#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct N { S32 id; char pad[8]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { char pad[0x14]; L l; };
extern "C" void fn_802DD32C(O* o, int id) {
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
