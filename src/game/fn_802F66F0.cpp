#include "port/types.h"
extern "C" void fn_801BBA44(void* p);
struct VB { virtual ~VB(); };
struct N : VB { char pad[0x78]; GP(N) next; GP(N) prev; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { S32 pad; GP(void) p4; char pad2[0x38]; L l; };
extern "C" void fn_802F66F0(O* o, int a) {
    if (o->p4) fn_801BBA44(o->p4);
    L* l = &o->l;
    if (l->flag) {
        if (*(GP(N)*)((char*)o + 0x40)) {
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
    if (a & 1) delete o;
}
