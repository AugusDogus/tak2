// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a3+0x28=0x3f800000,a3+0x2c=0,a3+0x30=0,a3+0x58=0x3f800000,a3+0x5c=0,a3+0x60=0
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
// Offset camera point: eye (cam +0x28) + unit(eye - target (cam +0x58)) * cfg's distance (+8), raised by cfg's
// height (+0xc).
extern "C" Vec3f* fn_80107F74(Vec3f* out, char* cfg, char* cam)
{
    float ax = F(F32, cam, 0x28), ay = F(F32, cam, 0x2c), az = F(F32, cam, 0x30);
    float dx = ax - F(F32, cam, 0x58), dy = ay - F(F32, cam, 0x5c), dz = az - F(F32, cam, 0x60);
    float len = fn_8018CF54(dx * dx + dy * dy + dz * dz);
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        dx *= inv; dy *= inv; dz *= inv;
    }
    float k = F(F32, cfg, 8);
    dx *= k; dy *= k; dz *= k;
    float rx = ax + dx, ry = ay + dy + F(F32, cfg, 0xc), rz = az + dz;
    out->x = rx;
    out->y = ry;
    out->z = rz;
    return out;
}
