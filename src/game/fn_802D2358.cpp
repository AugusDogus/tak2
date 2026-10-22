#include "port/types.h"
#include "game/vtab.h"
struct N { char a[8]; GP(N) next; };
struct L { char a[4]; GP(N) head; };
extern "C" int fn_802D2358(L* l)
{
    N* n = l->head;
    int c = 0;
    if (!n) return c;
    do {
        n = n->next;
        c++;
    } while (n);
    return c;
}
