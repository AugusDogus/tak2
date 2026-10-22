#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Q { V3 v; F32 w; };
extern "C" {
extern const F32 lbl_8037EDB0[];
extern const F32 lbl_8037EDB4[];
extern const F32 lbl_8037EDB8[];
int fn_8020F15C(Q*);
}
extern "C" void fn_8020FA64(Q* q, F32* o)
{
    if (!fn_8020F15C(q)) {
        o[0] = lbl_8037EDB0[0];
        o[15] = lbl_8037EDB0[0];
        o[14] = lbl_8037EDB4[0];
        o[1] = lbl_8037EDB4[0];
        o[2] = lbl_8037EDB4[0];
        o[3] = lbl_8037EDB4[0];
        o[4] = lbl_8037EDB4[0];
        o[5] = lbl_8037EDB0[0];
        o[6] = lbl_8037EDB4[0];
        o[7] = lbl_8037EDB4[0];
        o[8] = lbl_8037EDB4[0];
        o[9] = lbl_8037EDB4[0];
        o[10] = lbl_8037EDB0[0];
    } else {
        V3 p(q->v.x * q->v.x, q->v.y * q->v.y, q->v.z * q->v.z);
        float s = lbl_8037EDB8[0] / (p.x + p.y + p.z + q->w * q->w);
        V3 t(q->v.x * s, q->v.y * s, q->v.z * s);
        float xw = t.x * q->w;
        float yw = t.y * q->w;
        float zw = t.z * q->w;
        float xx = t.x * q->v.x;
        float yy = t.y * q->v.y;
        float zz = t.z * q->v.z;
        float xy = t.y * q->v.x;
        float xz = t.z * q->v.x;
        float yz = t.z * q->v.y;
        o[1] = xy + zw;
        o[2] = xz - yw;
        o[4] = xy - zw;
        o[0] = lbl_8037EDB0[0] - (yy + zz);
        o[5] = lbl_8037EDB0[0] - (xx + zz);
        o[6] = yz + xw;
        o[8] = xz + yw;
        o[9] = yz - xw;
        o[10] = lbl_8037EDB0[0] - (xx + yy);
        o[14] = lbl_8037EDB4[0];
        o[15] = lbl_8037EDB0[0];
        o[3] = lbl_8037EDB4[0];
        o[7] = lbl_8037EDB4[0];
    }
    o[11] = lbl_8037EDB4[0];
    o[12] = lbl_8037EDB4[0];
    o[13] = lbl_8037EDB4[0];
}
