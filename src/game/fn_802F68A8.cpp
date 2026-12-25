#include "port/types.h"
extern "C" void LevelObjectList__PushFreeEntry(void* a, void* n);
struct VB { virtual ~VB(); };
struct N : VB { char pad[0x78]; GP(N) next; GP(N) prev; };   // next at +0x7c, prev at +0x80 (were swapped: unlinking the head set it to prev; fixed 2026-10-07)
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { GP(void) p0; char pad[0x3c]; L l; };
extern "C" void LevelObjectList__FreeEntry(O* o, N* n) {
    if (n) {
        L* l = &o->l;
        if (l->head == n) l->head = n->next;
        else n->prev->next = n->next;
        if (l->tail == n) l->tail = n->prev;
        else n->next->prev = n->prev;
        if (l->flag) { if (n) delete n; }
        else { n->prev = 0; n->next = 0; }
        l->count = l->count - 1;
        LevelObjectList__PushFreeEntry(o->p0, n);
    }
}
