#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x188]; GP(N) next; char b[4]; S32 v190; };
extern "C" {
extern GP(N) lbl_80406380;
extern S32 lbl_80406384;
}
extern "C" void fn_802D24B4(void)
{
    N* n = lbl_80406380;
    if (n) {
        int z = 0;
        do {
            n->v190 = z;
            n = n->next;
        } while (n);
    }
    lbl_80406380 = 0;
    lbl_80406384 = 0;
}
