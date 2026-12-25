#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D617C[];
void HwLight__DisableFrom(void* p);
}
// Runs HwLight__DisableFrom on the second argument when either of the two counters is non-zero.
extern "C" void fn_8027933C(int a, void* b)
{
    if (lbl_803D617C[0] + lbl_803D617C[1]) HwLight__DisableFrom(b);
}
