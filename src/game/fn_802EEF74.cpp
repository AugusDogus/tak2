#include "port/types.h"
extern "C" { void LeafSystem__DetachInstances(void* o, int a, int b); void fn_802EED58(void* o, int a, int b); }
struct N { char pad[0x58]; S32 c58, c5c; char pad2[0x8]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { char pad[0x238]; L l; };
extern "C" void LeafSystem__DestroyGroup(O* o, N* n) {
    LeafSystem__DetachInstances(o, n->c58, n->c5c);
    fn_802EED58(o, n->c58, n->c5c);
    L* l = &o->l;
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    l->count = l->count - 1;
    delete n;
}
