#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_80381E94[], lbl_80381E98[]; }
struct Ob { char d[0x54]; VS8(a) virtual void Apply(); };   // vptr at +0x54, slot 8
// Stores the value (+0x34) clamped to [lo, hi] and runs the virtual.
extern "C" void fn_802686CC(char* o, float f)
{
    float lo = lbl_80381E94[0];
    float hi = lbl_80381E98[0];
    float v;
    if (f < lo) v = lo;
    else if (f <= hi) v = f;
    else v = hi;
    PORT_F(F32, o, 0x34) = v;
    ((Ob*)o)->Apply();
}
