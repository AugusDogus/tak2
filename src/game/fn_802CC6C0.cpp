#include "port/types.h"
struct N { char pad[8]; GP(N) next; };
struct O { char pad[4]; GP(N) first; };
extern "C" int fn_802CC6C0(O* o)
{
    int r = 0;
    N* n = o->first;
    if (!n) return 0;
    do {
        n = n->next;
        r++;
    } while (n);
    return r;
}
