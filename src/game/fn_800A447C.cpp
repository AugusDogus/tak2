#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_8035A5DC[];
extern float lbl_8035A5E0[];
float fn_8018D424(float);
float fn_8018D25C(float);
}

// R = A * B (3x3, row-vector convention).
static inline Mtx33 Mul3(const Mtx33& A, const Mtx33& B) {
    Mtx33 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = A.m[i * 3] * B.m[j] + A.m[i * 3 + 1] * B.m[3 + j] + A.m[i * 3 + 2] * B.m[6 + j];
    return r;
}
static inline Mtx33 RotYm(float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    Mtx33 m;
    m.m[0] = c;
    m.m[4] = 1.0f;
    m.m[1] = 0.0f;
    m.m[7] = 0.0f;
    m.m[2] = -s;
    m.m[8] = c;
    m.m[3] = 0.0f;
    m.m[5] = 0.0f;
    m.m[6] = s;
    return m;
}

// Place the end point of limb `idx` (cfg: angles +0x40, extents +0x50): rotate the axis offset
// by the joint angle (and the owner's twist +0x568) and add it to the limb origin; limb 0 writes
// +0xc from +0, the others write +0x18 from +0x24 with the sign of the offset and twist flipped.
extern "C" void fn_800A447C(char* o, char* cfg, int idx) {
    float a = F(float, cfg + 0x40, idx * 4);
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    float one = 1.0f;
    float zero = 0.0f;
    Mtx33 R;
    R.m[0] = one;
    R.m[7] = -s;
    R.m[8] = c;
    R.m[1] = zero;
    R.m[2] = zero;
    R.m[3] = zero;
    R.m[4] = c;
    R.m[5] = s;
    R.m[6] = zero;
    if (idx == 0) {
        float t = F(float, o, 0x568);
        if (t != zero) {
            Mtx33 R2 = RotYm(t);
            R = Mul3(R, R2);
        }
        Vec3f V(zero, zero, F(float, cfg + 0x50, idx));
        Vec3f W = V * R;
        V = W;
        F(Vec3f, cfg, 0xc) = F(Vec3f, cfg, 0) + V;
    } else {
        float t = F(float, o, 0x568);
        if (t != zero) {
            Mtx33 R2 = RotYm(-t);
            R = Mul3(R, R2);
        }
        Vec3f V(zero, zero, -F(float, cfg + 0x50, idx * 4));
        Vec3f W = V * R;
        V = W;
        F(Vec3f, cfg, 0x18) = F(Vec3f, cfg, 0x24) + V;
    }
}
