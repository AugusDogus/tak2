#include "port/types.h"
struct N { GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" int LevelObjectList__Add(L* l, N* n) {
    if (!n) return 0;
    N* h = l->head;
    if (h == 0) {
        l->tail = n; l->head = n;
        n->next = h; n->prev = h;
    } else {
        n->next = 0;
        n->prev = l->tail;
        l->tail->next = n;
        l->tail = n;
    }
    l->count = l->count + 1;
    return 1;
}
