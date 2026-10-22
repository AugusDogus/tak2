#include "port/types.h"
extern "C" {
extern F32 lbl_8037DC9C[];
void fn_80206BE4(void* o, float t, float b, int id);
}
// When pending (+0x26c) starts the ramp with the constant target and clears it; returns 1 when nothing was pending.
extern "C" int fn_802096DC(char* o)
{
    int r;
    if (!PORT_F(S32, o, 0x26c)) {
        r = 1;
    } else {
        fn_80206BE4(o, lbl_8037DC9C[0], PORT_F(F32, o, 0x3e8), 1);
        PORT_F(S32, o, 0x26c) = 0;
        r = 0;
    }
    return r;
}
