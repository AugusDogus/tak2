#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80381EA4[], lbl_80381EA8[];
float fn_80264844(void* p);
}
// Product of the base value and the two factors (+0x2c, +0x34), clamped to [lo, hi].
extern "C" float fn_80268A5C(char* o)
{
    float x = fn_80264844(PORT_F(char*, o, 0)) * PORT_F(F32, o, 0x2c) * PORT_F(F32, o, 0x34);
    float lo = lbl_80381EA4[0];
    float hi = lbl_80381EA8[0];
    float v = x;
    if (x < lo) v = lo;
    else if (x > hi) v = hi;
    return v;
}
