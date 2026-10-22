#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
struct O { char pad[0x18]; F32 f18, f1c, f20; };
extern "C" {
extern S32 lbl_80406090;
extern F32 lbl_803DA4B4[];
extern F32 lbl_803848A0[];
extern F32 lbl_803848A4[];
float fn_8018D424(float);
float fn_8018D25C(float);
}
extern "C" F32* fn_802B7538(O* o) {
    if (lbl_80406090 == 0) lbl_80406090 = 1;
    float a = o->f20;
    float z = lbl_803848A0[0];
    F32* m = lbl_803DA4B4;
    if (a == z) {
        float one = lbl_803848A4[0];
        m[14] = z; m[15] = one; m[0] = one;
        m[1] = z; m[2] = z; m[3] = z; m[4] = z;
        m[5] = one;
        m[6] = z; m[7] = z; m[8] = z; m[9] = z;
        m[10] = one;
        m[11] = z; m[12] = z; m[13] = z;
    } else {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        float one = lbl_803848A4[0];
        m[0] = c;
        m[4] = -s;
        m[15] = one;
        m[5] = c;
        m[14] = z;
        m[1] = s;
        m[2] = z; m[3] = z; m[6] = z; m[7] = z; m[8] = z; m[9] = z;
        m[10] = one;
        m[11] = z; m[12] = z; m[13] = z;
    }
    m[12] = o->f18;
    m[13] = o->f1c;
    return m;
}
