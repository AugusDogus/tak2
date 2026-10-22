// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000010=0,0x92000000=0x92100000,0x92000004=0x92100000,0x9210000c=0,0x92100008=0
// ppcdiff-coverage: the head-else branch (n->prev->next = n->next) is dead: n is always the current head
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct N { char a[8]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 cnt; GP(N) v10; };
extern "C" {
void fn_802E8700(L* l, N* n);
void fn_801BAC74(void* p);
}
extern "C" void fn_802E8040(L* l)
{
    while (l->v10) fn_802E8700(l, l->v10);
    N* n = l->head;
    if (n) {
        int z = 0;
        do {
            if (l->head == n) l->head = n->next;
            else n->prev->next = n->next;
            if (l->tail == n) l->tail = n->prev;
            else n->next->prev = n->prev;
            n->prev = (N*)z;
            n->next = (N*)z;
            l->cnt = l->cnt - 1;
            fn_801BAC74(n);
            n = l->head;
        } while (n);
    }
}
