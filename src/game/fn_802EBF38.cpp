#include "port/types.h"
extern "C" void GroundDecalSet__Destroy(void* p, int a);
struct N { char pad[0x54]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { GP(void) p0; char pad[0x14]; L l; };
extern "C" void GroundDecalMgr__Destroy(O* o, int a) {
    L* l = &o->l;
    if (l->flag) {
        if (*(GP(N)*)((char*)o + 0x18)) {
            do {
                N* n = l->head;
                l->head = n->next;
                if (l->tail == n) l->tail = n->prev;
                else n->next->prev = n->prev;
                if (l->flag) { if (n) GroundDecalSet__Destroy(n, 3); }
                else { n->prev = 0; n->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    if (o->p0) delete (char*)o->p0;
    if (a & 1) delete o;
}
