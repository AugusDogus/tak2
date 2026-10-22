#include "port/types.h"
extern "C" { extern F32 lbl_80406F88; float fn_8018D424(float); float fn_8018D25C(float); }
extern "C" void fn_801B74A0(F32* c, F32* out, float angle, float r) {
    float rr = r;
    float a = angle * lbl_80406F88;
    float u = fn_8018D424(a);
    float v = fn_8018D25C(a);
    out[0] = rr * u + c[0];
    out[2] = rr * v + c[2];
}
