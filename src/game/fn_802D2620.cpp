#include "port/types.h"
#include "game/vtab.h"
struct N {
    char pad0[4]; GP(N) v4; GP(N) next; char d[0x18c];
    VS3(a)
    virtual void s3();
    virtual void s4();
};
extern "C" void fn_802D2620(N* o)
{
    N* n;
    o->s3();
    n = o->v4;
    if (n) {
        do {
            n->s4();
            n = n->next;
        } while (n);
    }
}
