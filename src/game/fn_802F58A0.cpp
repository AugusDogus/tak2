#include "port/types.h"
struct N { GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" int LevelObjectList__Remove(L* l, N* n) {
    if (!n) return 0;
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    l->count = l->count - 1;
    return 1;
}
