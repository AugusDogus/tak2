#include "port/types.h"
struct N { GP(N) prev; GP(N) next; virtual ~N(); };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
extern "C" void LevelObjectList__Destroy(L* l, int a) {
    if (l->flag) {
        if (l->head) {
            do {
                N* n = l->head;
                l->head = n->next;
                if (l->tail == n) l->tail = n->prev;
                else n->next->prev = n->prev;
                if (l->flag) { if (n) delete n; }
                else { n->prev = 0; n->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    if (a & 1) delete l;
}
