// ppcdiff-plain: off the two release loops end only when the real fn_802EFF8C/fn_802EEF74 unlink the head (+0x254, +0x238), and the node list is random; steered below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000254=0x83000000,0x81000238=0x84000000,0x81000000=0x82000000,0x81000004=0x82000100,0x8100000c=2,0x8200007c=0,0x82000080=0x82000100,0x8200017c=0x82000000,0x82000180=0 PPC_AFTER=fn_802EFF8C:0x81000254+0=0;fn_802EEF74#1:0x81000238+0=0x84000100;fn_802EEF74#2:0x81000238+0=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000254=0,0x81000238=0,0x81000000=0
// ppcdiff-coverage: the 3 uncovered instructions unlink a node that is not the head; the loop always removes the headx82000000,0x81000004=0x82000100,0x8100000c=2,0x8200007c=0,0x82000080=0x82000100,0x8200017c=0x82000000,0x82000180=0,0x81000004=0x82000000,0x82000080=0,0x8100000c=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000254=0,0x81000238=0,0x81000000=0
// ppcdiff-coverage: the 3 uncovered instructions unlink a node that is not the head; the loop always removes the head
#include "port/types.h"
extern "C" { void fn_802EFF8C(void* o, void* n); void fn_802EEF74(void* o, void* n); }
struct N { char pad[0x7c]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" void fn_802EE728(char* o) {
    while (*(GP(void)*)(o + 0x254)) fn_802EFF8C(o, *(GP(void)*)(o + 0x254));
    while (*(GP(void)*)(o + 0x238)) fn_802EEF74(o, *(GP(void)*)(o + 0x238));
    *(S32*)(o + 0x234) = 0;
    L* l = (L*)o;
    N* n = l->head;
    if (n) {
        do {
            if (l->head == n) l->head = n->next;
            else n->prev->next = n->next;
            if (l->tail == n) l->tail = n->prev;
            else n->next->prev = n->prev;
            n->prev = 0;
            n->next = 0;
            l->count = l->count - 1;
            delete n;
            n = l->head;
        } while (n);
    }
    *(S32*)(o + 0x10) = 0;
}
