// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
extern F32 lbl_80381E6C[], lbl_80381E70[];
float fn_8025E5D0(void* p);
}
// The value (+0x94) plus the object's float (+4), clamped to [lo, hi].
extern "C" float fn_80267CA8(char* o)
{
    float x = PORT_F(F32, o, 0x94) + fn_8025E5D0(PORT_F(char*, o, 4));
    float lo = lbl_80381E6C[0];
    float hi = lbl_80381E70[0];
    float v = x;
    if (x < lo) v = lo;
    else if (x > hi) v = hi;
    return v;
}
