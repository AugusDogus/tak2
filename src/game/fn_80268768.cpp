#include "port/types.h"
#include "game/vtab.h"
static inline float Clamp(float v, float lo, float hi)
{
    if (!(v >= lo)) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
struct Ob { char d[0x38]; F32 f38, f3c; char pad[0x54 - 0x40]; VS8(f0) VS1(f1) virtual void s9(); };
extern "C" void fn_80268768(Ob* o, float a, float b) {
    o->f38 = Clamp(a, 0.0f, 1.0f);
    o->f3c = Clamp(b, 0.0f, 1.0f);
    o->s9();
}
