#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; };
extern "C" {
extern F32 lbl_803D5278[];
extern F32 lbl_803848A8[];
extern GP(N) lbl_803DAF40[];
void fn_802B724C(N* n, int v);
}
extern "C" void TextureMgr__UpdateAnimations(void)
{
    short v = (int)(lbl_803D5278[0] * lbl_803848A8[0]);
    N* n = lbl_803DAF40[0];
    if (n) do {
        fn_802B724C(n, v);
        n = n->next;
    } while (n);
}
