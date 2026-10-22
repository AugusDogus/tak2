#include "port/types.h"
extern "C" {
extern F32 lbl_80381E64[], lbl_80381E68[];
float fn_8025E560(void* p);
}
// The value (+0x90) plus the object's float (+4), clamped to [lo, hi].
extern "C" float fn_80267C38(char* o)
{
    float x = PORT_F(F32, o, 0x90) + fn_8025E560(PORT_F(char*, o, 4));
    float lo = lbl_80381E64[0];
    float hi = lbl_80381E68[0];
    float v = x;
    if (x < lo) v = lo;
    else if (x > hi) v = hi;
    return v;
}
