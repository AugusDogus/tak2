#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[4]; U32 fl; char b[6]; U16 k; };
extern "C" { extern GP(N) lbl_803D6F9C[]; }
extern "C" void EffectHandle__ClearFrontPriorityForGroup(int k)
{
    N* n = lbl_803D6F9C[0];
    if (!n) return;
    do {
        if (n->k == k) n->fl = n->fl & ~0x40;
        n = n->next;
    } while (n);
}
