#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; U32 fl; };
struct G { char a[0x14]; GP(N) head; char b[0x38]; S32 on; };
extern "C" {
extern G lbl_803D6224;
void fn_8028B568(void* n, void* a);
}
extern "C" void SceneLights__RenderProjectedLights(void* a)
{
    G* g = &lbl_803D6224;
    if (!g->on) return;
    N* n = g->head;
    if (!n) return;
    do {
        unsigned f = n->fl;
        if (f & 1) {
            f &= 8;
            if (f) if (f == 8) fn_8028B568(n, a);
        }
        n = n->next;
    } while (n);
}
