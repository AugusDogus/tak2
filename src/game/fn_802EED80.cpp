// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct E { char a[2]; U16 h2; char b[0x1bc]; };
extern "C" void fn_802EED80(int u, E* e, int n, int on)
{
    if (n <= 0) return;
    int cnt = n;
    do {
        if (on) e->h2 = e->h2 & ~1;
        else e->h2 = e->h2 | 1;
        e = e + 1;
    } while (--cnt);
}
