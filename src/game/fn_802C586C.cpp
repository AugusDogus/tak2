#include "port/types.h"
extern "C" void fn_802C5B48(void* p, int a);
struct N { char pad[0x94]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
extern "C" void fn_802C586C(L* l, int a) {
    if (l->flag) {
        if (l->head) {
            do {
                N* n = l->head;
                l->head = n->next;
                if (l->tail == n) l->tail = n->prev;
                else n->next->prev = n->prev;
                if (l->flag) { if (n) fn_802C5B48(n, 3); }
                else { n->prev = 0; n->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    if (a & 1) delete l;
}
