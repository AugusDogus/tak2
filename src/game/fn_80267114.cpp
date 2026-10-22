#include "port/types.h"
extern "C" { extern F32 lbl_80381E2C[], lbl_80381E30[]; }
extern "C" float fn_80267114(char* o, float f)
{
    float lo = lbl_80381E2C[0];
    float x = f / PORT_F(F32, o, 0x10);
    float hi = lbl_80381E30[0];
    float v = lo;
    if (!(x < lo)) { v = x; if (x > hi) v = hi; }
    return v;
}
