#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" void fn_802DD32C(void* o, int id);
struct N { S32 id; F32 a, b; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { char pad[0x14]; L l; };
extern "C" void fn_802DD274(O* o, int id, float a, float b) {
    if (id) {
        fn_802DD32C(o, id);
        N* n = new N;
        if (n) {
            n->id = id;
            n->a = a;
            n->b = b;
            L* l = &o->l;
            N* h = l->head;
            if (h == 0) {
                l->tail = n;
                l->head = n;
                n->prev = (N*)h;
                n->next = (N*)h;
            } else {
                n->next = 0;
                n->prev = l->tail;
                l->tail->next = n;
                l->tail = n;
            }
            l->count = l->count + 1;
        }
    }
}
