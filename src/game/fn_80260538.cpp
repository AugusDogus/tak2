#include "port/types.h"
extern "C" void Heap_Delete(void* p);
struct N { char pad[0x64]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { char pad[0xa0]; L l; };
extern "C" void StreamQueue__ClearPending(O* o) {
    L* l = &o->l;
    if (l->head) {
        do {
            N* n = l->head;
            l->head = n->next;
            if (l->tail == n) l->tail = n->prev;
            else n->next->prev = n->prev;
            if (l->flag) delete n;
            else { n->prev = 0; n->next = 0; }
            l->count = l->count - 1;
        } while (l->head);
    }
}
