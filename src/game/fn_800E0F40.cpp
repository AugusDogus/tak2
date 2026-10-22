// ppcdiff-run: PPC_ARGS=a2=1,f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000,0x92100004=0x40000000
// ppcdiff-run: PPC_ARGS=a2=1,f1=50.0,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.5,f2=2.0
// ppcdiff-run: PPC_ARGS=a2=1,f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000,a3+0=0,a3+8=0
// ppcdiff-run: PPC_ARGS=a2=1,f1=0.5,f2=0.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_FEWVALS=3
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
static inline float Fabs(float x)
{
    union { F32 f; U32 u; } v;
    v.f = x;
    v.u &= 0x7fffffff;
    return v.f;
}
// Steering push of a vehicle-like body (p) along a given flat direction (third sibling of fn_800E0874): applied when
// `on` is set and the squared distance d2 is below the square of the config value +0, with the config speed +4.
extern "C" void fn_800E0F40(char* p, int on, Vec3f* dir, float d2, float mass)
{
    if (on == 0)
        return;
    char* cfg = F(GP(char), p, 0x9a8);
    if (OGe(d2, F(F32, cfg, 0) * F(F32, cfg, 0)))
        return;
    float dx = dir->x, dz = dir->z;
    volatile float zero = 0.0f;
    float dy = zero;
    float len = fn_8018CF54(Mulf(dx, dx) + 0.0f + Mulf(dz, dz));
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        dx = Mulf(dx, inv);
        dz = Mulf(dz, inv);
        dy = Mulf(dy, inv);
    }
    float k = F(F32, F(GP(char), p, 0x9a8), 4);
    float im = 1.0f / mass;
    const F32* B = &F(F32, p, 0x88c);
    float ry = Mulf(dy, k) - B[13], rx = Mulf(dx, k) - B[12], rz = Mulf(dz, k) - B[14];
    float tz = rz * B[10] + (rx * B[8] + Mulf(ry, B[9]));
    float tx = rz * B[2] + (rx * B[0] + Mulf(ry, B[1]));
    float ty = rz * B[6] + (rx * B[4] + Mulf(ry, B[5]));
    float ax = Mulf(Mulf(tx, 0.033330000936985016f), im);
    float az = Mulf(Mulf(tz, 0.033330000936985016f), im);
    float ay = Mulf(Mulf(ty, 0.033330000936985016f), im);
    float x = F(F32, p, 0x8d8) + ax, y = F(F32, p, 0x8dc) + ay, z = F(F32, p, 0x8e0) + az;
    F(F32, p, 0x8d8) = x;
    F(F32, p, 0x8e0) = z;
    F(F32, p, 0x8dc) = y;
}
