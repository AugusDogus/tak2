#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x3b0]; GP(N) v3b0; GP(N) v3b4; };
struct S { GP(N) head; GP(N) tail; S32 pad; S32 cnt; };
struct L { S32 v0; S s; };
extern "C" int Water__AddSurface(L* l, N* n)
{
    if (!n) return 0;
    S* q = &l->s;
    N* h = q->head;
    if (!h) {
        q->tail = n;
        l->s.head = n;
        n->v3b4 = h;
        n->v3b0 = h;
    } else {
        n->v3b4 = 0;
        n->v3b0 = q->tail;
        q->tail->v3b4 = n;
        q->tail = n;
    }
    q->cnt = q->cnt + 1;
    return 1;
}
