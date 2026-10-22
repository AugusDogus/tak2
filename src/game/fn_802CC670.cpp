#include "port/types.h"
#include "game/vtab.h"
struct N { char a[8]; GP(N) next; };
struct L { char a[4]; GP(N) head; };
extern "C" N* fn_802CC670(L* l)
{
    N* n = l->head;
    if (n) {
        if (n->next) {
            do {
                n = n->next;
            } while (n->next);
        }
    }
    return n;
}
