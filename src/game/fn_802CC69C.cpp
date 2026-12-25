#include "port/types.h"
#include "game/vtab.h"
struct N { char a[8]; GP(N) next; };
struct L { char a[4]; GP(N) head; };
extern "C" N* EzNode__GetChildAt(L* l, int k)
{
    N* n = l->head;
    int c = k;
    if (c <= 0) return n;
    do {
        if (n) n = n->next;
    } while (--c);
    return n;
}
