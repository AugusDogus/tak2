#include "port/types.h"
extern "C" void DebugWindow__Destroy(void* p, int a);
struct N { char pad[0x94]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
extern "C" void DebugWindowGroup__Destroy(L* l, int a) {
    if (l->flag) {
        if (l->head) {
            do {
                N* n = l->head;
                l->head = n->next;
                if (l->tail == n) l->tail = n->prev;
                else n->next->prev = n->prev;
                if (l->flag) { if (n) DebugWindow__Destroy(n, 3); }
                else { n->prev = 0; n->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    if (a & 1) delete l;
}
