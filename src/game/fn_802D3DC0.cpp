#include "port/types.h"
#include "game/vtab.h"
struct N {
    char pad0[4];
    GP(N) v4;
    GP(N) next;
    char d[0x18c];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS3(g)
    virtual void s51();
    virtual void s52();
};
extern "C" void fn_802D3DC0(N* o)
{
    o->s51();
    N* n = o->v4;
    if (n) {
        do {
            n->s52();
            n = n->next;
        } while (n);
    }
}
