#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[0x8c]; S32 h; S32 on; };
extern "C" {
extern GP(N) lbl_803D6D2C[];
extern F32 lbl_80383F48[];
int fn_8029D664(int h, int a, float f);
}
extern "C" void ShadowMgr__AddLightToAll(int a)
{
    N* n = lbl_803D6D2C[0];
    if (n) do {
        if (n->on) fn_8029D664(n->h, a, lbl_80383F48[0]);
        n = n->next;
    } while (n);
}
