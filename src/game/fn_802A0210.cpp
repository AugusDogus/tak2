#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_80383FE0[], lbl_80383FE4[], lbl_80383FE8[]; }
extern "C" void fn_802A0210(F32* o, float a, float b, float c, float d)
{
    float k0 = lbl_80383FE0[0];
    float k1 = lbl_80383FE4[0];
    float z = lbl_80383FE8[0];
    c = a + c;
    a = a * k0;
    float b2 = b * k1;
    o[0] = a;
    o[2] = z;
    c = c * k0;
    o[1] = b2;
    b = b + d;
    o[3] = c;
    b = b * k1;
    o[4] = b2;
    o[5] = z;
    o[6] = c;
    o[7] = b;
    o[8] = z;
    o[9] = a;
    o[11] = z;
    o[10] = b;
}
