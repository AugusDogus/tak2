#include "port/types.h"
extern "C" float lbl_8038A51C[];
extern "C" float lbl_8038A520[];
extern "C" float lbl_8038A524[];
extern "C" float lbl_8038A528[];
extern "C" float lbl_80406F88;
extern "C" float fn_8018D25C(float);
extern "C" float fn_8018D424(float);
extern "C" void fn_802F562C(F32* m, float fov, float aspect, float n, float f) {
    float one = lbl_8038A51C[0];
    float z = lbl_8038A520[0];
    float half = fov * lbl_80406F88 * lbl_8038A524[0];
    m[0] = one;
    m[15] = one;
    m[1] = z; m[2] = z; m[3] = z; m[4] = z;
    m[6] = z; m[7] = z; m[8] = z; m[9] = z;
    m[11] = z; m[12] = z; m[13] = z; m[14] = z;
    m[5] = one;
    m[10] = one;
    float t = fn_8018D25C(half) / fn_8018D424(half);
    m[15] = z;
    m[11] = lbl_8038A528[0];
    m[5] = t;
    m[14] = (n + n) * f / (n - f);
    m[0] = t / aspect;
    m[10] = (n + f) / (n - f);
}
