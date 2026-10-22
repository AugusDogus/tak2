#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037F158[], lbl_8037F15C[], lbl_8037F160[], lbl_8037F164[], lbl_8037F168[];
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_802154B0(float*, Vec3f*);  // in a2=3 out a1=9
}
static inline Vec3f Row(const Vec3f& v, const float* m)
{
    return Vec3f(v.x * m[0] + v.y * m[3] + v.z * m[6],
                 v.x * m[1] + v.y * m[4] + v.z * m[7],
                 v.x * m[2] + v.y * m[5] + v.z * m[8]);
}
extern "C" void fn_802161F4(char* o, float ang)
{
    Vec3f& p = F(Vec3f, o, 0x1c);
    Vec3f v(-p.x, -p.y, -p.z);
    float M[9];
    fn_802154B0(M, &v);
    float one = lbl_8037F158[0];
    float zero = lbl_8037F15C[0];
    float A[9];
    A[0] = one; A[1] = zero; A[2] = zero; A[3] = zero; A[4] = one; A[5] = zero; A[6] = zero; A[7] = zero; A[8] = one;
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    float B[9];
    B[0] = one; B[1] = zero; B[2] = zero;
    B[3] = zero; B[4] = c; B[5] = s;
    B[6] = zero; B[7] = -s; B[8] = c;
    float C[9];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            C[i * 3 + j] = A[i * 3] * B[j] + A[i * 3 + 1] * B[3 + j] + A[i * 3 + 2] * B[6 + j];
    for (int i = 0; i < 9; i++)
        A[i] = C[i];
    Vec3f f(zero, zero, lbl_8037F160[0]);
    Vec3f w = Row(f, A);
    Vec3f w2 = w;
    Vec3f x = Row(w2, M);
    Vec3f x2 = x;
    float lo = lbl_8037F164[0];
    float hi = lbl_8037F168[0];
    float y = x2.y;
    float yy;
    if (!(y >= lo))
        yy = lo;
    else {
        yy = y;
        if (!(y <= hi))
            yy = hi;
    }
    x2.y = yy;
    F(Vec3f, o, 0x1c) = x2;
}
