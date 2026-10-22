// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0
// ppcdiff-run: --sane PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Collision response direction of a player ability block (s): `dir` is laid into the plane of normal n (its y solved
// from the plane equation) and normalised into +0x28b0; it is then scaled by the mass-weighted speed
// (m1 * +0x27f8 + m2 * (v . dir)) / (m1 + m2), or zeroed when the masses sum to ~0.
extern "C" void fn_8013296C(char* s, Vec3f* dir, Vec3f* n, Vec3f* v, float m1, float m2)
{
    float x = dir->x, z = dir->z;
    F(U32, s, 0x28b0) = F(U32, dir, 0);
    F(U32, s, 0x28b4) = F(U32, dir, 4);
    F(U32, s, 0x28b8) = F(U32, dir, 8);
    float y = (-(x * n->x) - z * n->z) / n->y;
    F(F32, s, 0x28b4) = y;
    float inv = 1.0f / fn_8018CF54(Mulf(x, x) + Mulf(y, y) + Mulf(z, z));
    x = x * inv; y = y * inv; z = z * inv;
    F(F32, s, 0x28b0) = x;
    F(F32, s, 0x28b8) = z;
    F(F32, s, 0x28b4) = y;
    float sum = m1 + m2;
    if (!Tiny(sum, 1.0f)) {
        float k = 1.0f / sum;
        float dot = Mulf(v->x, x) + Mulf(v->y, y) + Mulf(v->z, z);
        float sp = k * (m1 * F(F32, s, 0x27f8) + Mulf(m2, dot));
        F(F32, s, 0x28b0) = x * sp;
        F(F32, s, 0x28b8) = z * sp;
        F(F32, s, 0x28b4) = y * sp;
    } else {
        F(F32, s, 0x28b0) = 0.0f;
        F(F32, s, 0x28b8) = 0.0f;
        F(F32, s, 0x28b4) = 0.0f;
    }
}
