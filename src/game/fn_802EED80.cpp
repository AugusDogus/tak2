#include "port/types.h"
#include "game/vtab.h"
struct E { char a[2]; U16 h2; char b[0x1bc]; };
extern "C" void LeafSystem__SetInstancesVisible(int u, E* e, int n, int on)
{
    if (n <= 0) return;
    int cnt = n;
    do {
        if (on) e->h2 = e->h2 & ~1;
        else e->h2 = e->h2 | 1;
        e = e + 1;
    } while (--cnt);
}
