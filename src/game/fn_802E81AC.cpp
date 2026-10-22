// ppcdiff-run: PPC_RET=fn_801CB364=0x81000000,fn_801BA0CC=0x82000000 PPC_POKE=a1+0=0,a1+4=0
// ppcdiff-run: PPC_RET=fn_801CB364=0x81000000,fn_801BA0CC=0x82000000 PPC_POKE=a1+0=0x83000000,a1+4=0x83000000
// ppcdiff-run: PPC_RET=fn_801CB364=0x81000000,fn_801BA0CC=0
// ppcdiff-run: PPC_RET=fn_801CB364=0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801BA0CC=0 PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct N { S32 a; S32 b; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 cnt; };
extern "C" {
S32* fn_801CB364(int a, int b, int c, int d);   // guest record
N* fn_801BA0CC(int n, int a);
}
extern "C" N* fn_802E81AC(L* l, int a, int b)
{
    S32* src = fn_801CB364(a, b, 0, 0);
    N* r = 0;
    if (!src) return r;
    N* n = fn_801BA0CC(0x10, 8);
    if (!n) return 0;
    n->a = src[0];
    n->b = src[1];
    if (l->head == 0) {
        l->tail = n;
        l->head = n;
        n->prev = 0;   // the original stores the old (null) head it loaded for the test, not the new node
        n->next = 0;
    } else {
        n->next = 0;
        n->prev = l->tail;
        l->tail->next = n;
        l->tail = n;
    }
    l->cnt = l->cnt + 1;
    return n;
}
