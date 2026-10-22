// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a5=0,f1=0.016 PPC_POKE=a1+0x5dc=0x3a83126f,a1+0x5d8=0x3a83126f
// ppcdiff-run: --sane PPC_ARGS=a5=0,f1=0.016 PPC_POKE=a1+0x5dc=0x3a83126f,a1+0x5d8=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=a5=1,f1=0.016 PPC_POKE=a1+0x5dc=0x3a83126f,a1+0x5d8=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=a5=1,f1=0.0 PPC_POKE=a1+0x5dc=0x3a83126f
// ppcdiff-run: --sane PPC_ARGS=a5=1,f1=0.016 PPC_POKE=a1+0x5dc=0x42c80000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
// The quotient b / a would overflow (or a is zero / denormal): compared by the float exponents, as the original does.
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// Drag-limited step of the swim state (s; config at +8) for the wanted velocity v over dt: nothing (result 0)
// below the squared speed +0x5dc, or below +0x5d8 unless forced. Otherwise the speed is damped by the implicit
// quadratic-drag factor (sqrt(k + 0.25) - 0.5) / k with k = |v| * config +0x20 * dt; the damped velocity goes to
// *vel, its step (times dt) to *step, and 1 is returned.
extern "C" int fn_80150430(char* s, Vec3f* v, Vec3f* step, Vec3f* vel, int force, float dt)
{
    float m2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (OLt(m2, F(F32, s, 0x5dc))) return 0;
    if (force == 0 && OLt(m2, F(F32, s, 0x5d8))) return 0;
    float k = fn_8018CF54(m2) * F(F32, F(GP(char), s, 8), 0x20) * dt;
    float r = fn_8018CF54(k + 0.25f) - 0.5f;
    if (Tiny(k, r)) return 0;
    float q = r / k;
    float x = v->x * q, y = v->y * q, z = v->z * q;
    vel->y = y;
    vel->z = z;
    vel->x = x;
    float sx = vel->x * dt, sy = vel->y * dt, sz = vel->z * dt;
    step->z = sz;
    step->x = sx;
    step->y = sy;
    return 1;
}
