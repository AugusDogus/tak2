#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x58]; GP(N) next; };
struct L { char a[0x18]; GP(N) head; };
extern "C" void fn_802EAD10(N* n, int a);
extern "C" void fn_802EC13C(L* l, int a)
{
    N* n = l->head;
    if (n) {
        do {
            fn_802EAD10(n, a);
            n = n->next;
        } while (n);
    }
}
