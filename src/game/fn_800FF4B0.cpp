// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0x3f000000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0x40000000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0x200,a1+0xf0=0x3f000000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0x3f000000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a2+0=0x3f800000,a2+4=0x40000000,a2+8=0x40400000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0xbf000000 PPC_ARGS=f1=0.5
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
// Limits how far a wanted point p may be from the follower's position (s+0x3c) this frame: unless the owner's model
// (s+0x10 -> +0x80) has flag 0x200, p is pulled in to position + direction * (rate s+0xf0 * dt * distance) when it
// is farther away than that.
extern "C" void fn_800FF4B0(char* s, Vec3f* p, float dt)
{
    float ax = p->x - F(F32, s, 0x3c), ay = p->y - F(F32, s, 0x40), az = p->z - F(F32, s, 0x44);
    float len = fn_8018CF54(Mulf(ax, ax) + Mulf(ay, ay) + Mulf(az, az));
    float alen = Fabs(len);
    float dx = p->x - F(F32, s, 0x3c), dy = p->y - F(F32, s, 0x40), dz = p->z - F(F32, s, 0x44);
    float l2 = fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    if (Tiny(l2, 1.0f))
        return;
    float inv = 1.0f / l2;
    dx = Mulf(dx, inv);
    dz = Mulf(dz, inv);
    dy = Mulf(dy, inv);
    if (F(S32, F(GP(char), F(GP(char), s, 0x10), 0x80), 0x104) & 0x200)
        return;
    float step = Mulf(Mulf(F(F32, s, 0xf0), dt), alen);
    if (OLe(Fabs(len), step))
        return;
    float x, y, z;
    if (!OGe(len, 0.0f)) {
        float mx = Mulf(dx, step), my = Mulf(dy, step), mz = Mulf(dz, step);
        z = F(F32, s, 0x44) - mz;
        y = F(F32, s, 0x40) - my;
        x = F(F32, s, 0x3c) - mx;
    } else {
        float mx = Mulf(dx, step), my = Mulf(dy, step), mz = Mulf(dz, step);
        z = F(F32, s, 0x44) + mz;
        y = F(F32, s, 0x40) + my;
        x = F(F32, s, 0x3c) + mx;
    }
    p->z = z;
    p->x = x;
    p->y = y;
}
