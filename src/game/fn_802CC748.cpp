#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; };
extern "C" int EzNode__GetDepth(GP(N)* h)
{
    N* n = *h;
    int c = 0;
    if (n) {
        do {
            n = n->next;
            c++;
        } while (n);
    }
    return c;
}
