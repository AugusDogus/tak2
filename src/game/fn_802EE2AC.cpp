#include "port/types.h"
struct V3 { F32 x, y, z; };
struct P2 { F32 a, b; };
extern "C" {
extern const F32 lbl_8038A25C[];
extern const F32 lbl_8038A260[];
extern P2 lbl_803E0330[];
void fn_8029F8F0(int);
void fn_8029F578(int, int, int, int, V3*, P2*, S32*);
float fn_8018D424(float);
float fn_8018D25C(float);
}
struct O { S32 h; };
extern "C" void fn_802EE2AC(O* o, float cx, float cy, float w, S32* col, float asp, float ang)
{
    V3 q[4];
    P2 uv[4];
    int c4[4];
    fn_8029F8F0(o->h);
    float hx = w * lbl_8038A25C[0];
    float hy = w * (asp * lbl_8038A25C[0]);
    float z = lbl_8038A260[0];
    q[0].x = cx - hx;
    q[0].y = cy - hy;
    q[0].z = z;
    q[1].x = cx + hx;
    q[1].y = cy - hy;
    q[1].z = z;
    q[2].x = cx + hx;
    q[2].y = cy + hy;
    q[2].z = z;
    q[3].x = cx - hx;
    q[3].y = cy + hy;
    q[3].z = z;
    if (ang != lbl_8038A260[0]) {
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        float h = lbl_8038A25C[0];
        float s2 = s * h;
        float c2 = c * h;
        float o1 = s2 - c2;
        float o2 = -(s2 + c2);
        for (int k = 0; k < 4; k++) {
            float a = lbl_803E0330[k].a;
            float b = lbl_803E0330[k].b;
            float u = c * a - s * b;
            float v = s * a + c * b;
            uv[k].a = u + o1 + h;
            uv[k].b = v + o2 + h;
        }
    }
    c4[3] = *col;
    c4[0] = *col;
    c4[1] = *col;
    c4[2] = *col;
    fn_8029F578(o->h, 0x45, 0x8000, 0x20, q, ang != lbl_8038A260[0] ? uv : 0, c4);
}
