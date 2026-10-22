#include "port/types.h"
extern "C" {
extern F32 lbl_8037DB5C[], lbl_8037DB60[], lbl_8037DB64[];
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
}
// Sets the angle y (+0x2a4) wrapped into [-pi, pi] (constant when out of range) and flags the change at +0x208.
extern "C" void fn_80205680(char* o, float a)
{
    if (a > lbl_8037DB5C[0] || a < lbl_8037DB60[0]) a = lbl_8037DB64[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    char* v = o + 0x2a0;
    PORT_F(F32, v, 4) = a;
    PORT_F(S32, o, 0x208) = 1;
}
