#include "port/types.h"
#include "math/vec.h"
struct O { char pad[4]; F32 f4, f8, fc; };

extern "C" float expf(float);
extern "C" int fn_80201B6C(O* o, float t, F32* out) {
    if (IsZero(t, o->f8)) return 0;
    float a = o->f8 / t;
    float b = a + o->fc;
    float d1 = (expf(b) - expf(-b)) * 0.5f;
    float c = a - o->fc;
    float d2 = expf(c) - expf(-c);
    *out = t * (d2 * 0.5f + d1) - o->f4;
    return 1;
}
