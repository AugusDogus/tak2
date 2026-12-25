#include "port/types.h"
#include "game/vtab.h"
struct E { S32 v0; char a[0x10]; S32 v14; char b[8]; S16 h20; S32 v24; S16 h28; char c[2]; };
struct P { U32 n; S32 v4; GP(E) e; };
extern "C" void AnimPose__ResetChannels(P* p, unsigned mask, int v)
{
    unsigned i = 0;
    E* e = p->e;
    unsigned bit = 1;
    if (i >= p->n) return;
    do {
        if (bit & mask) {
            e->v0 = 0;
            e->h20 = 1;
            e->h28 = v;
            e->v24 = -1;
            e->v14 = 0;
        }
        i++;
        e++;
        bit = bit << 1;
    } while (i < p->n);
}
