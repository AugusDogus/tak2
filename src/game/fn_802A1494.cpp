#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; char a[4]; S32 cnt; GP(N) free; };
extern "C" {
extern GP(L) lbl_803D70A0[];
void SwooshGenerator__Destroy(N* n, int a);
}
extern "C" void SwooshGenerator__Remove(N* n)
{
    L* l = lbl_803D70A0[0];
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    l->cnt = l->cnt - 1;
    if (n) {
        SwooshGenerator__Destroy(n, 2);
        n->prev = l->free;
        l->free = n;
    }
}
