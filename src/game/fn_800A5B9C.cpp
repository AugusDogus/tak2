// ppcdiff-run: PPC_ARGS=a2=0xb0015
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a3+8=0x40a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a3+8=0xc0a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x41200000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a3+8=0x41a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x41400000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x418=0x3f800000,a1+0x41c=0,a1+0x420=0,a1+0x424=0x3f800000,a1+0x428=0,a1+0x42c=0,a3+8=0x40000000,a3+0xc=0,a3+0x10=0,a3+0x18=0x40000000
// ppcdiff-run: PPC_ARGS=a2=5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
void fn_800A5068(char*, Vec3f*);         // in a2=3
float fn_8018CF54(float);                // sqrt
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Message handler of a segment-shaped hazard (s; end points s+0x418 and s+0x424): on a sphere query 0xb0015 (centre
// data+8, radius data+0x18) that reaches the segment, fn_800A5068 is called with a copy of the centre.
extern "C" void fn_800A5B9C(char* s, int msg, char* data, char* from)
{
    if (msg != 0xb0015)
        return;
    float ax = F(F32, s, 0x418), ay = F(F32, s, 0x41c), az = F(F32, s, 0x420);
    float dx = F(F32, s, 0x424) - ax, dy = F(F32, s, 0x428) - ay, dz = F(F32, s, 0x42c) - az;
    float len = fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    float cx, cy, cz;
    if (len == 0.0f) {
        cx = F(F32, s, 0x418);
        cy = F(F32, s, 0x41c);
        cz = F(F32, s, 0x420);
    } else {
        float inv = 1.0f / len;
        float ny = Mulf(dy, inv), nz = Mulf(dz, inv), nx = Mulf(dx, inv);
        float wx = F(F32, data, 8) - F(F32, s, 0x418);
        float wy = F(F32, data, 0xc) - F(F32, s, 0x41c);
        float wz = F(F32, data, 0x10) - F(F32, s, 0x420);
        float t = Mulf(wx, nx) + Mulf(wy, ny) + Mulf(wz, nz);
        if (!OGe(t, 0.0f)) {
            cx = F(F32, s, 0x418);
            cy = F(F32, s, 0x41c);
            cz = F(F32, s, 0x420);
        } else if (!OLe(t, len)) {
            cx = F(F32, s, 0x424);
            cy = F(F32, s, 0x428);
            cz = F(F32, s, 0x42c);
        } else {
            cx = F(F32, s, 0x418) + Mulf(nx, t);
            cy = F(F32, s, 0x41c) + Mulf(ny, t);
            cz = F(F32, s, 0x420) + Mulf(nz, t);
        }
    }
    float ex = F(F32, data, 8) - cx, ey = F(F32, data, 0xc) - cy, ez = F(F32, data, 0x10) - cz;
    float r = F(F32, data, 0x18);
    if (!OGe(Mulf(ex, ex) + Mulf(ey, ey) + Mulf(ez, ez), Mulf(r, r)))
    {
        PORT_TEMP(Vec3f, c)(F(F32, data, 8), F(F32, data, 0xc), F(F32, data, 0x10));
        fn_800A5068(s, &c);
    }
}
