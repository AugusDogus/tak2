#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x98]; GP(N) next; };
struct L { GP(N) head; };
extern "C" {
void fn_802C5FA8(N* n);
void fn_802C6250(N* n, int a);
}
extern "C" void fn_802C5A9C(L* l, int on)
{
    if (!l) return;
    N* n = l->head;
    if (!n) return;
    do {
        if (on) fn_802C5FA8(n);
        else fn_802C6250(n, 1);
        n = n->next;
    } while (n);
}
