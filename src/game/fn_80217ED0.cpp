#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037F270[];
extern const F32 lbl_8037F274[];
extern const F32 lbl_8037F278[];
extern Vec3f lbl_803D6148;
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, int);  // in a1=3 a2=3
}
static inline void Mul33(F32* M, const F32* R)
{
    float P[9];
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float t = M[r * 3 + 1] * R[3 + c];
            t = M[r * 3] * R[c] + t;
            P[r * 3 + c] = M[r * 3 + 2] * R[6 + c] + t;
        }
    }
    for (int i = 0; i < 9; i++)
        M[i] = P[i];
}
static inline Vec3f VM(const Vec3f& v, const F32* M)
{
    float x = v.y * M[3];
    x = v.x * M[0] + x;
    x = v.z * M[6] + x;
    float y = v.y * M[4];
    y = v.x * M[1] + y;
    y = v.z * M[7] + y;
    float z = v.y * M[5];
    z = v.x * M[2] + z;
    z = v.z * M[8] + z;
    return Vec3f(x, y, z);
}
extern "C" void fn_80217ED0(char* o, int a2)
{
    char* par = F(char*, o, 0x1c);
    if (par)
        F(Vec3f, o, 0x2c) = F(Vec3f, par, 0x34);
    float one = lbl_8037F270[0];
    float zero = lbl_8037F274[0];
    float M[9];
    M[0] = one;
    M[4] = one;
    M[8] = one;
    M[1] = zero;
    M[2] = zero;
    M[3] = zero;
    M[5] = zero;
    M[6] = zero;
    M[7] = zero;
    float R[9];
    float a = F(float, o, 0x10);
    float sa = fn_8018D424(a);
    float ca = fn_8018D25C(a);
    R[0] = one;
    R[7] = -sa;
    R[4] = ca;
    R[8] = ca;
    R[1] = zero;
    R[5] = sa;
    R[2] = zero;
    R[3] = zero;
    R[6] = zero;
    Mul33(M, R);
    float b = F(float, o, 0x14);
    float sb = fn_8018D424(b);
    float cb = fn_8018D25C(b);
    R[0] = cb;
    R[2] = -sb;
    R[8] = cb;
    R[4] = one;
    R[1] = zero;
    R[7] = zero;
    R[3] = zero;
    R[5] = zero;
    R[6] = sb;
    Mul33(M, R);
    Vec3f V(zero, lbl_8037F278[0], one);
    float len = V.Length();
    float inv = one / len;
    V = V * inv;
    float s3 = F(float, o, 0x18);
    V.z = V.z * s3;
    Vec3f W = VM(V, M);
    if (par)
        W = VM(W, (F32*)(par + 0x40));
    Vec3f P(F(float, o, 0x2c), F(float, o, 0x30), F(float, o, 0x34));
    Vec3f Wp(W.x + P.x, W.y + P.y, W.z + P.z);
    fn_8021428C(&Wp, (Vec3f*)(o + 0x2c), &lbl_803D6148, a2);
}
