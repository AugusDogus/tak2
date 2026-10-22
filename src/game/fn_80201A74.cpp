#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=2.0,f2=1.0,f3=1.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=2.0,f2=1.0,f3=-1.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=2.0,f2=1.0,f3=0.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=1.0,f2=-1.0,f3=0.5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=1.0,f2=1.0,f3=2.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=2.0,f2=1.0,f3=-1.9999999
#include "math/vec.h"
struct O { char pad[4]; F32 f4, f8, fc; };
extern "C" {
extern const F32 lbl_8037D338[];
extern const F32 lbl_8037D33C[];
extern const F32 lbl_8037D340[];
extern F32 lbl_80405FA8;
float fn_8030BA8C(float);
float fabsf(float);
}
extern "C" int fn_80201A74(O* o, float a, float b, float c) {
    if (a <= fabsf(c) || !(b >= lbl_8037D338[0])) return 0;
    float r = c / a;
    o->f4 = a;
    o->f8 = b * lbl_8037D33C[0];
    float rr = r * r;
    float one = lbl_8037D340[0];
    float d = one - rr;
    float res;
    if (d <= lbl_8037D338[0]) {
        res = lbl_80405FA8;
    } else {
        float s = fn_8018CF54(d);
        float n = r + one;
        if (IsZero(s, n)) res = lbl_80405FA8;
        else res = fn_8030BA8C(n / s);
    }
    o->fc = res;
    return 1;
}
