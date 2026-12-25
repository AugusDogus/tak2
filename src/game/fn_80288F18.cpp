// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float fn_8018D424(float);
extern F32 lbl_80383A50[];
extern F32 lbl_80383A54[];
extern F32 lbl_80383A58[];

typedef struct { F32 v0, v1, v2; } mt_vec3_f32;
void fn_80288F18(void *arg0) {
    mt_vec3_f32 sp8;
    mt_vec3_f32 sp18;
    float temp_f0;
    float temp_f31;
    float fz;
    float fy;
    float fx;
    float x;
    float y;
    float z;
    float var_f13;
    F32 *base;

    var_f13 = lbl_80383A50[0];
    if (PORT_F(U8, arg0, 0x44) & 1) {
        if (PORT_F(F32, arg0, 0x24) == lbl_80383A54[0]) {
            var_f13 = (PORT_F(F32, arg0, 0x34) * fn_8018D424(PORT_F(F32, arg0, 0x28))) + PORT_F(F32, arg0, 0x30);
        } else {
            temp_f31 = fn_8018D424(PORT_F(F32, arg0, 0x28));
            temp_f0 = PORT_F(F32, arg0, 0x24);
            var_f13 = (PORT_F(F32, arg0, 0x34) * ((temp_f31 + fn_8018D424(temp_f0 * (PORT_F(F32, arg0, 0x28) - temp_f0))) * lbl_80383A58[0])) + PORT_F(F32, arg0, 0x30);
        }
    }
    base = (F32 *)((char *)arg0 + 0x18);
    fy = base[1];
    fz = base[2];
    var_f13 = var_f13 * PORT_F(F32, arg0, 0x38);
    fx = base[0];
    z = fz * var_f13;
    y = fy * var_f13;
    sp8.v2 = z;
    x = fx * var_f13;
    sp8.v1 = y;
    sp8.v0 = x;
    sp18.v0 = fx;
    sp18.v1 = fy;
    sp18.v2 = fz;
    *(mt_vec3_f32 *)arg0 = sp8;
}
}
