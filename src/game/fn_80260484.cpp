#include "port/types.h"
extern "C" { void fn_80261038(void* o); }
struct N { char pad[0x64]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { char pad[0x50]; S32 c50; char pad2[0x30]; S32 c84; S32 pad88; S32 c8c; char pad3[0x10]; L l; };
extern "C" void StreamQueue__Kill(O* o) {
    L* l = &o->l;
    fn_80261038(o);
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
    int z = 0;
    o->c84 = z;
    o->c50 = 2;
    o->c8c = z;
}
