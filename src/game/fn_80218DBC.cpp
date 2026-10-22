#include "port/types.h"
extern "C" const float lbl_8037F6A0[];   // 0.0
extern "C" const float lbl_8037F6A4[];   // 1.0
struct V3 { F32 x, y, z; };
extern "C" V3 lbl_803D56A0;
// Static initialisation: up vector (0, 1, 0), priority 0xffff.
extern "C" void fn_80218DBC(int init, int prio)
{
    if (prio == 0xffff && init) {
        lbl_803D56A0.x = lbl_8037F6A0[0];
        lbl_803D56A0.y = lbl_8037F6A4[0];
        lbl_803D56A0.z = lbl_8037F6A0[0];
    }
}
