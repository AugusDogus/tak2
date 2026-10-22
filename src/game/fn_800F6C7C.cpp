#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/m4.h"
extern "C" {
extern const F32 lbl_8035ED24[];
extern const F32 lbl_8035ED28[];
extern F32 lbl_80406F88;
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8000FBA0(void*, void*);  // out a1=16 in a2=16
void fn_800FAB3C(char*, Vec3f*, Vec3f*, float);
}

static inline M4 Ident() {
    M4 m;
    m.m[0][0] = 1.0f; m.m[0][1] = 0.0f; m.m[0][2] = 0.0f; m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f; m.m[1][1] = 1.0f; m.m[1][2] = 0.0f; m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f; m.m[2][1] = 0.0f; m.m[2][2] = 1.0f; m.m[2][3] = 0.0f;
    m.m[3][0] = 0.0f; m.m[3][1] = 0.0f; m.m[3][2] = 0.0f; m.m[3][3] = 1.0f;
    return m;
}
static inline M4 RotX(float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    M4 m = Ident();
    m.m[1][1] = c; m.m[1][2] = s; m.m[2][1] = -s; m.m[2][2] = c;
    return m;
}
static inline M4 RotY(float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    M4 m = Ident();
    m.m[0][0] = c; m.m[0][2] = -s; m.m[2][0] = s; m.m[2][2] = c;
    return m;
}
static inline M4 RotZ(float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    M4 m = Ident();
    m.m[0][0] = c; m.m[0][1] = s; m.m[1][0] = -s; m.m[1][1] = c;
    return m;
}

// Position a point of an object (+0x30 pos) offset from P: pick the pose height (f22 by
// proximity, set flag 0x400000 when close and free), build the rotation Rx*Rz then Ry by the
// object's yaw (+0xe0 plus f2, degrees), invert both and rotate the offset (0, f22, f1) with
// them; the result (plus the object's own offsets +0x64) lands in `out`, adjusted by
// fn_800FAB3C unless `flag`.
extern "C" void fn_800F6C7C(char* a, Vec3f* P, Vec3f* out, int flag, float f1, float f2, float f3, float f21) {
    Vec3f d = F(Vec3f, a, 0x30) - *P;
    float r = F(float, a, 0xfc);
    float f22;
    if (!((d * d).Ref().Sum() >= r * r * lbl_8035ED24[0]) && !(F(unsigned, a, 0x14) & 0x1180200)) {
        F(unsigned, a, 0x14) |= 0x400000;
        f22 = lbl_8035ED28[0];
    } else {
        F(unsigned, a, 0x14) &= ~0x400000u;
        f22 = f3;
    }
    Vec3f v8(0.0f, f22, f1);
    Vec3f ang(0.0f, (f2 + F(float, a, 0xe0)) * lbl_80406F88, 0.0f);
    M4 Mx = RotX(0.0f);
    M4 My = RotY(ang.y);
    M4 Mz = RotZ(ang.z);
    M4 C;
    MulAffine(C, Mx, Mz, 0.0f, 1.0f);
    M4 Inv1;
    fn_8000FBA0(&Inv1, &C);
    M4 D;
    MulAffine(D, My, Inv1, 0.0f, 1.0f);
    M4 Inv2;
    fn_8000FBA0(&Inv2, &D);
    Vec3f t(v8.x * Inv2.m[0][0] + v8.y * Inv2.m[1][0] + v8.z * Inv2.m[2][0] + Inv2.m[3][0],
            v8.x * Inv2.m[0][1] + v8.y * Inv2.m[1][1] + v8.z * Inv2.m[2][1] + Inv2.m[3][1],
            v8.x * Inv2.m[0][2] + v8.y * Inv2.m[1][2] + v8.z * Inv2.m[2][2] + Inv2.m[3][2]);
    *out = t;
    *out = *out + *P;
    out->y = P->y + f22 + F(float, a, 0x68);
    if (flag == 0) {
        fn_800FAB3C(a, P, out, f21);
        out->x = out->x + F(float, a, 0x64);
        out->z = out->z + F(float, a, 0x6c);
    }
}
