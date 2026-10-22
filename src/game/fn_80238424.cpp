#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { void fn_802B1CE8(void); void fn_802B1D78(void); }
struct N { char pad[0x84]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { S32 pad; L l; };
extern "C" void fn_80238424(O* o, int a) {
    fn_802B1CE8();
    L* l = &o->l;
    fn_802B1D78();
    if (l->flag) {
        if (o->l.head) {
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
    }
    if (a & 1) delete o;
}
