#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[0x8c]; S32 h; };
extern "C" {
extern GP(N) lbl_803D6D2C[];
void fn_8029DAF4(int h, int a);
}
extern "C" void ShadowMgr__RemoveLightFromAll(int a)
{
    N* n = lbl_803D6D2C[0];
    if (n) do {
        fn_8029DAF4(n->h, a);
        n = n->next;
    } while (n);
}
