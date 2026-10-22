#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037F150[];
extern const float lbl_8037F154[];
float fn_8018D424(float);
float fn_8018D25C(float);
}
extern "C" void fn_80215F50(char* o, float ang)
{
    float one = lbl_8037F150[0];
    float zero = lbl_8037F154[0];
    Mtx33 a;
    a.m[0] = one; a.m[1] = zero; a.m[2] = zero;
    a.m[3] = zero; a.m[4] = one; a.m[5] = zero;
    a.m[6] = zero; a.m[7] = zero; a.m[8] = one;
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    Mtx33 b;
    b.m[0] = c; b.m[1] = zero; b.m[2] = -s;
    b.m[3] = zero; b.m[4] = one; b.m[5] = zero;
    b.m[6] = s; b.m[7] = zero; b.m[8] = c;
    Mtx33 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = a.m[i * 3] * b.m[j] + a.m[i * 3 + 1] * b.m[3 + j] + a.m[i * 3 + 2] * b.m[6 + j];
    a = r;
    Vec3f v = F(Vec3f, o, 0x1c);
    Vec3f t = v * a;
    F(Vec3f, o, 0x1c) = t;
}
