// ppcdiff-run: PPC_ARGS=f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000,0x92100010=0x40000000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0x40000000,a2+0x34=0x3f800000,a2+0x38=0,a2+0x3c=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.5,f2=0.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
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
// Steering push of a vehicle-like body (p) away from `tgt` when nearer than its config distance (p+0x9a8 -> +0x20):
// sibling of fn_800E0874 with the full 3D direction from the target to the body and the config speed +0x10.
extern "C" void fn_800E0B6C(char* p, char* tgt, float dist, float mass)
{
    char* cfg = F(GP(char), p, 0x9a8);
    if (OGe(dist, F(F32, cfg, 0x20)))
        return;
    float dz = F(F32, p, 0x3c) - F(F32, tgt, 0x3c), dx = F(F32, p, 0x34) - F(F32, tgt, 0x34), dy = F(F32, p, 0x38) - F(F32, tgt, 0x38);
    float len = fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        dx = Mulf(dx, inv);
        dz = Mulf(dz, inv);
        dy = Mulf(dy, inv);
    }
    float k = F(F32, F(GP(char), p, 0x9a8), 0x10);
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
