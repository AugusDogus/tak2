#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x14]; S32 v14; };
extern "C" {
extern GP(N) lbl_80405910;
extern S32 lbl_80405914;
void DebugWindowGroup__SetVisible(N* n, int k);
void DebugConsole__Fill(int p, int a, int b);
}
extern "C" void DebugWindowGroup__Activate(N* n)
{
    N* cur = lbl_80405910;
    if (n == cur) return;
    DebugWindowGroup__SetVisible(cur, 0);
    if (lbl_80405914) DebugConsole__Fill(lbl_80405914, 0xb2, 7);
    lbl_80405910 = n;
    DebugWindowGroup__SetVisible(n, 1);
}
