#include "math/vec.h"
extern "C" {
extern float lbl_8037CA68[];
extern float lbl_8037CA6C[];
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_801BDA74(Vec3f*, Vec3f*, int);
}
extern "C" void fn_801E11CC(void* a, void* b) {
    float x = fn_802AB6B8(a, b);
    Mtx33 R;
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float ang = fn_802AB6B8(a, b);
    float w = fn_802AB6B8(a, b);
    int p = fn_802AB650(a, b);
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    float zf = lbl_8037CA68[0];
    float one = lbl_8037CA6C[0];
    R.m[0] = c; R.m[2] = -s; R.m[4] = one; R.m[6] = s; R.m[8] = c;
    R.m[1] = zf; R.m[3] = zf; R.m[5] = zf; R.m[7] = zf;
    Vec3f d(zf, zf, w);
    Vec3f pos(x, y, z);
    Vec3f rot = d * R;
    Vec3f q = pos + rot;
    fn_801BDA74(&pos, &q, p);
}
