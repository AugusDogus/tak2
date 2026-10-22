#include "port/types.h"
struct O { char pad[0x48]; F32 f48; };
extern "C" {
extern F32 lbl_80381B08[];
extern F32 lbl_80381B0C[];
void fn_80260B6C(O*);
}
inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" int fn_802605D0(O* o, float v)
{
    float r = Clamp(v, lbl_80381B08[0], lbl_80381B0C[0]);
    if (o->f48 != r) {
        o->f48 = r;
        fn_80260B6C(o);
    }
    return 1;
}
