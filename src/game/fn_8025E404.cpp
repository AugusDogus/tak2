#include "port/types.h"
extern "C" { float fn_8020CA60(void); extern const F32 lbl_80381990[]; extern const F32 lbl_80381998[]; extern const F32 lbl_8038199C[]; extern const F32 lbl_803819A0[]; }
struct O { char pad[8]; signed char b8, b9; };
extern "C" float fn_8025E404(O* o) {
    float x = fn_8020CA60();
    int a = o->b8;
    int c = o->b9;
    float v = (x * (float)(c - a) + (float)a) * lbl_80381998[0];
    if (v >= lbl_8038199C[0]) { float r = v; if (!(v <= lbl_803819A0[0])) r = lbl_803819A0[0]; return r; }
    return lbl_8038199C[0];
}
