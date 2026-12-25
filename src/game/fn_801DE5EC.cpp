#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA08[], lbl_8037CA0C[];
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
}
// Sets the entry's float (+0x8c) from the channel clamped into [lo, hi].
extern "C" void Instance__SetAlphaOther(char* o, int ch)
{
    char* h = (char*)ts_PopInt(o, ch);
    float f = ts_PopFloat(o, ch);
    if (f < lbl_8037CA08[0]) f = lbl_8037CA08[0];
    if (f > lbl_8037CA0C[0]) f = lbl_8037CA0C[0];
    PORT_F(F32, h, 0x8c) = f;
}
