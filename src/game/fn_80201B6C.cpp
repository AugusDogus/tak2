#include "port/types.h"
#include "math/vec.h"
struct O { char pad[4]; F32 f4, f8, fc; };
extern "C" float lbl_8037D344[];
extern "C" float fn_8018C46C(float);
extern "C" int fn_80201B6C(O* o, float t, F32* out) {
    if (IsZero(t, o->f8)) return 0;
    float a = o->f8 / t;
    float b = a + o->fc;
    float d1 = (fn_8018C46C(b) - fn_8018C46C(-b)) * lbl_8037D344[0];
    float c = a - o->fc;
    float d2 = fn_8018C46C(c) - fn_8018C46C(-c);
    *out = t * (d2 * lbl_8037D344[0] + d1) - o->f4;
    return 1;
}
