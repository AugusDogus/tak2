#include "port/types.h"
extern "C" {
extern S32 lbl_803D6BE4[];
int fn_802B1C34(int);                    // render state entry value
int fn_802B1D60(int);
void fn_802B20C0(int, int);              // set render state entry
}
// Render state 0x17: forced to 0 unless allowed.
extern "C" void RenderState__SetState23(int v)
{
    int ok;
    if (!fn_802B1C34(0x17) && fn_802B1D60(0x17)) ok = 0;
    else ok = lbl_803D6BE4[0];
    if (!ok) v = 0;
    fn_802B20C0(0x17, v);
}
