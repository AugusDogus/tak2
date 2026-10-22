#include "port/types.h"
extern "C" { extern F32 lbl_80381E24[], lbl_80381E28[]; }
extern "C" float fn_802670C4(char* o, float f)
{
    float lo = lbl_80381E24[0];
    float x = f / PORT_F(F32, o, 0x10);
    float hi = lbl_80381E28[0];
    float v = lo;
    if (!(x < lo)) { v = x; if (x > hi) v = hi; }
    return lbl_80381E28[0] - v;
}
