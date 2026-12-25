#include "port/types.h"
struct O { char pad[0x10]; F32 f10; };
static inline float Clamp(float v, float lo, float hi)
{
    if (!(v >= lo)) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
extern "C" float fn_80267114(O* o, float f) { return Clamp(f / o->f10, 0.0f, 1.0f); }
