#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x14]; S32 v14; };
extern "C" {
extern GP(N) lbl_80405910;
extern S32 lbl_80405914;
void fn_802C5A9C(N* n, int k);
void fn_802C5B10(int p, int a, int b);
}
extern "C" void fn_802C59F4(N* n)
{
    N* cur = lbl_80405910;
    if (n == cur) return;
    fn_802C5A9C(cur, 0);
    if (lbl_80405914) fn_802C5B10(lbl_80405914, 0xb2, 7);
    lbl_80405910 = n;
    fn_802C5A9C(n, 1);
}
