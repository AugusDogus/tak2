#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; U32 fl; };
struct G { char a[0x14]; GP(N) head; char b[0x38]; S32 on; };
extern "C" { extern G lbl_803D6224; }
extern "C" void SceneLights__RefreshProjectedFlag(void)
{
    G* g = &lbl_803D6224;
    N* n = g->head;
    g->on = 0;
    if (!n) return;
    do {
        if ((n->fl & 9) == 9) { g->on = 1; return; }
        n = n->next;
    } while (n);
}
