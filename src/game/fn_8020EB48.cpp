#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct M { char pad[4]; F32 f4; char pad1[0x14 - 8]; F32 f10; char pad2[0x20 - 0x18]; F32 f18, f1c, f20; };
extern "C" {
extern F32 lbl_8037ED38[];
extern F32 lbl_8037ED3C[];
extern F32 lbl_8037ED40[];
extern F32 lbl_80406F68;
float fn_8018C020(float);
float fn_8018C24C(float, float);
}
static inline float Atan2(float y, float x) {
    float z = lbl_8037ED3C[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_8037ED40[0];
        return -lbl_80406F68 * lbl_8037ED40[0];
    }
    return fn_8018C24C(y, x);
}
extern "C" int fn_8020EB48(M* m, F32* out) {
    if (!(m->f1c <= lbl_8037ED38[0])) return 0;
    float p = fn_8018C020(-m->f1c);
    float yaw = Atan2(m->f18, m->f20);
    float roll = Atan2(m->f4, m->f10);
    out[2] = roll;
    out[0] = p;
    out[1] = yaw;
    return 1;
}
