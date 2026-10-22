#include "port/types.h"
extern "C" { extern F32 lbl_8040571C, lbl_80405718; }
// Sets the value at +0x14 clamped to the global limits (unless locked at +0x7c); returns the previous value.
extern "C" float fn_80211888(char* o, float v)
{
    if (PORT_F(S32, o, 0x7c)) return PORT_F(F32, o, 0x14);
    if (v > lbl_8040571C) v = lbl_8040571C;
    if (v < lbl_80405718) v = lbl_80405718;
    float old = PORT_F(F32, o, 0x14);
    PORT_F(F32, o, 0x14) = v;
    return old;
}
