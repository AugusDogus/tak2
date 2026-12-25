#include "port/types.h"
extern "C" float lbl_80406F88;
extern "C" float fn_8018D25C(float);
extern "C" float fn_8018D424(float);
struct Mtx44 {
    F32 m[16];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
extern "C" void fn_802F562C(Mtx44* o, float fov, float aspect, float n, float f) {
    o->SetIdentity();
    float half = fov * lbl_80406F88 * 0.5f;
    float t = fn_8018D25C(half) / fn_8018D424(half);
    o->m[0] = t / aspect;
    o->m[5] = t;
    o->m[10] = (n + f) / (n - f);
    o->m[11] = -1.0f;
    o->m[14] = 2.0f * n * f / (n - f);
    o->m[15] = 0.0f;
}
