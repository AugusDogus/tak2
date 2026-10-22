#include "port/types.h"
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
static inline V3 operator*(const V3& v, float k) { return V3(v.x * k, v.y * k, v.z * k); }
static inline V3 operator+(const V3& a, const V3& b) { return V3(a.x + b.x, a.y + b.y, a.z + b.z); }
struct CB { char pad[0x14]; VS1(a) virtual V3 S1(float); };
struct C : CB { char pad2[0x60 - 0x18]; F32 t0; F32 u; GP(V3) p0; GP(V3) p1; GP(V3) p2; GP(V3) p3; };
extern "C" {
extern S32 lbl_804057B0;
extern const F32 lbl_80382D9C[];
extern const F32 lbl_80382DA0[];
extern const F32 lbl_80382DA4[];
void fn_801BCD70(int);
void fn_801BCE44(int);
}
extern "C" V3* fn_8026F01C(V3* out, C* c, float t)
{
    if (c->t0 != t)
        c->S1(t);
    fn_801BCD70(lbl_804057B0);
    float u = c->u;
    float a = lbl_80382D9C[0] - u;
    float k2 = lbl_80382DA0[0];
    float A = a * a * k2;
    V3 s0 = *c->p0 * -A;
    float B = u * (a * lbl_80382DA4[0]);
    float w1 = A - B;
    float C2 = u * u * k2;
    float w2 = B - C2;
    V3 s1 = s0 + *c->p1 * w1;
    V3 s2 = s1 + *c->p2 * w2;
    V3 s3 = s2 + *c->p3 * C2;
    fn_801BCE44(lbl_804057B0);
    *out = s3;
    return out;
}
