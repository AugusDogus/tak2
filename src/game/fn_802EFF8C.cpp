#include "port/types.h"
extern "C" { void LeafSystem__DetachInstances(void* o, int a, int b); void fn_802EED58(void* o, int a, int b); }
struct N { char pad[0x1c]; S32 c1c, c20, c24; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { char pad[0x254]; L l; };
extern "C" void LeafSystem__DestroyCluster(O* o, N* n) {
    if (n) {
        L* l = &o->l;
        if (l->head == n) l->head = n->next;
        else n->prev->next = n->next;
        if (l->tail == n) l->tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        l->count = l->count - 1;
        if (n->c1c) LeafSystem__DetachInstances(o, n->c20, n->c24);
        fn_802EED58(o, n->c20, n->c24);
        delete n;
    }
}
