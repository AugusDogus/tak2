#include "port/types.h"
extern "C" {
extern F32 lbl_8037DB68[], lbl_8037DB6C[], lbl_8037DB70[];
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
}
// Sets the angle z (+0x2a8) wrapped into [-pi, pi] (constant when out of range) and flags the change at +0x208.
extern "C" void fn_80205704(char* o, float a)
{
    if (a > lbl_8037DB68[0] || a < lbl_8037DB6C[0]) a = lbl_8037DB70[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    char* v = o + 0x2a0;
    PORT_F(F32, v, 8) = a;
    PORT_F(S32, o, 0x208) = 1;
}
