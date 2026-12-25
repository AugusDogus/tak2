#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern U32 lbl_80406060; }
extern "C" void HwLight__DisableFrom(int i)
{
    if (i > 3) return;
    unsigned m = lbl_80406060;
    do {
        m &= ~(1 << i);
        i++;
    } while (i <= 3);
    lbl_80406060 = m;
}
