#include "port/types.h"
extern "C" {
extern F32 lbl_8037DB50[], lbl_8037DB54[], lbl_8037DB58[];
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
}
// Sets the angle x (+0x2a0) wrapped into [-pi, pi] (constant when out of range) and flags the change at +0x208.
extern "C" void fn_80205600(char* o, float a)
{
    if (a > lbl_8037DB50[0] || a < lbl_8037DB54[0]) a = lbl_8037DB58[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    PORT_F(F32, o, 0x2a0) = a;
    PORT_F(S32, o, 0x208) = 1;
}
