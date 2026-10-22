#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA08[], lbl_8037CA0C[];
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
}
// Sets the entry's float (+0x8c) from the channel clamped into [lo, hi].
extern "C" void fn_801DE5EC(char* o, int ch)
{
    char* h = (char*)fn_802AB650(o, ch);
    float f = fn_802AB6B8(o, ch);
    if (f < lbl_8037CA08[0]) f = lbl_8037CA08[0];
    if (f > lbl_8037CA0C[0]) f = lbl_8037CA0C[0];
    PORT_F(F32, h, 0x8c) = f;
}
