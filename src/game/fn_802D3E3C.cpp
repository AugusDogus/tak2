#include "port/types.h"
#include "game/vtab.h"
struct N {
    char pad0[4];
    GP(N) v4;
    GP(N) next;
    char d[0x18c];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS5(g)
    virtual void s53();
    virtual void s54();
};
extern "C" void fn_802D3E3C(N* o)
{
    o->s53();
    N* n = o->v4;
    if (n) {
        do {
            n->s54();
            n = n->next;
        } while (n);
    }
}
