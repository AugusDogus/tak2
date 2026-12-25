#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x40]; S32 v40; char b[0x370]; GP(N) v3b4; };
struct L { char a[4]; GP(N) head; };
extern "C" N* Water__FindPoolByNumber(L* l, int k)
{
    N* n = l->head;
    if (n) {
        do {
            if (k == n->v40) return n;
            n = n->v3b4;
        } while (n);
    }
    return 0;
}
