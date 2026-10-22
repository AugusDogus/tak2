// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x3f800000,a2+0x1c=0
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x3f800000,a2+0x1c=1
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x41200000,a2+0x1c=1
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0,a2+0x1c=1
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x3f800000,a2+0x1c=1,a2+0x24=0,a2+0x28=0x3f800000,a2+0x2c=0,a2+0x30=0x3f800000,a2+0x34=0x3f800000,a2+0x38=0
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
// Push-out vector of a sphere contact record (c: radius +8, squared distance +0xc, direction +0x30): zero when not
// penetrating or at the centre, else direction * (radius / distance - 1); with a constraint axis (c+0x1c set,
// axis c+0x24) the component along that axis is removed. Returned through out.
extern "C" Vec3f* fn_80108248(Vec3f* out, char* c)
{
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float rad = F(F32, c, 8);
    if (!OGe(F(F32, c, 0xc), rad * rad)) {
        float d = fn_8018CF54(F(F32, c, 0xc));
        if (!Tiny(d, F(F32, c, 8))) {
            float k = F(F32, c, 8) / d - 1.0f;
            x = Mulf(F(F32, c, 0x30), k);
            z = Mulf(F(F32, c, 0x38), k);
            y = Mulf(F(F32, c, 0x34), k);
            if (F(S32, c, 0x1c) != 0) {
                float nx = F(F32, c, 0x24), ny = F(F32, c, 0x28), nz = F(F32, c, 0x2c);
                float num = Mulf(x, nx) + Mulf(y, ny) + Mulf(z, nz);
                float t = num / fn_8018CF54(Mulf(nx, nx) + Mulf(ny, ny) + Mulf(nz, nz));
                x = x - Mulf(F(F32, c, 0x24), t);
                y = y - Mulf(F(F32, c, 0x28), t);
                z = z - Mulf(F(F32, c, 0x2c), t);
            }
        }
    }
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
