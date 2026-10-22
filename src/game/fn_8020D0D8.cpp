#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
struct M { char pad[4]; F32 f4; char pad1[0x10 - 8]; F32 f10; char pad2[0x18 - 0x14]; F32 f18, f1c, f20; };
extern "C" {
extern F32 lbl_8037ECD8[];
extern F32 lbl_8037ECDC[];
extern F32 lbl_8037ECE0[];
extern F32 lbl_80406F68;
float fn_8018C020(float);
float fn_8018C24C(float, float);
}
static inline float Atan2(float y, float x) {
    float z = lbl_8037ECDC[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_8037ECE0[0];
        return -lbl_80406F68 * lbl_8037ECE0[0];
    }
    return fn_8018C24C(y, x);
}
extern "C" int fn_8020D0D8(M* m, F32* out) {
    if (!(m->f1c <= lbl_8037ECD8[0])) return 0;
    float p = fn_8018C020(-m->f1c);
    float yaw = Atan2(m->f18, m->f20);
    float roll = Atan2(m->f4, m->f10);
    out[2] = roll;
    out[0] = p;
    out[1] = yaw;
    return 1;
}
