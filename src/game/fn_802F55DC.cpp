#include "port/types.h"
extern "C" { extern F32 lbl_80406404, lbl_80406408, lbl_8040640C, lbl_80406410; extern const F32 lbl_8038A518[]; extern char lbl_803E744C[]; void fn_802F562C(char* p, float, float, float, float); }
extern "C" int fn_802F55DC(float a, float b, float c, float d) {
    float dd = d - c; lbl_80406408 = c; lbl_8040640C = d; lbl_80406410 = lbl_8038A518[0] / dd; lbl_80406404 = b;
    fn_802F562C(lbl_803E744C, a, b, c, d);
    return 1;
}
