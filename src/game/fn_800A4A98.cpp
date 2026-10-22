// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a1+0x444=0x41200000,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0
// ppcdiff-run: PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a1+0x444=0x41200000,a2+0=0x41a00000,a2+4=0xbf800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0
// ppcdiff-run: PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a1+0x444=0xc1200000,a2+0=0x40a00000,a2+4=0,a2+8=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803C6074[3];              // offset of the last tested point from the rail
float fn_8018CF54(float);                // sqrt
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Projects a point onto the rail of a moving platform (s; ends s+0x418 and s+0x424, length s+0x444): the travelled
// fraction s+0x40c (clamped to 0..1), the point's offset from the rail in lbl_803C6074, and bit 0x20000000 of
// s+0x768 = the offset points against the rail's side normal s+0x430.
extern "C" void fn_800A4A98(char* s, Vec3f* p)
{
    float ax = F(F32, s, 0x418);
    float dy = F(F32, s, 0x428) - F(F32, s, 0x41c), dz = F(F32, s, 0x42c) - F(F32, s, 0x420), dx = F(F32, s, 0x424) - ax;
    float wx = p->x - ax, wy = p->y - F(F32, s, 0x41c), wz = p->z - F(F32, s, 0x420);
    float num = Mulf(wx, dx) + Mulf(wy, dy) + Mulf(wz, dz);
    float den = Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz);
    float t = num / den;
    float cx = ax + Mulf(dx, t), cy = F(F32, s, 0x41c) + Mulf(dy, t), cz = F(F32, s, 0x420) + Mulf(dz, t);
    float ex = cx - ax, ey = cy - F(F32, s, 0x41c), ez = cz - F(F32, s, 0x420);
    float r = fn_8018CF54(Mulf(ex, ex) + Mulf(ey, ey) + Mulf(ez, ez)) / F(F32, s, 0x444);
    float m = 0.0f;
    if (!OLe(r, 0.0f))
        m = r;
    float m2 = 1.0f;
    if (!OGe(m, 1.0f))
        m2 = m;
    F(F32, s, 0x40c) = m2;
    float oz = p->z - cz, oy = p->y - cy, ox = p->x - cx;
    lbl_803C6074[1] = oy;
    lbl_803C6074[0] = ox;
    lbl_803C6074[2] = oz;
    float dot = Mulf(F(F32, s, 0x430), lbl_803C6074[0]) + Mulf(F(F32, s, 0x434), lbl_803C6074[1]) + Mulf(F(F32, s, 0x438), lbl_803C6074[2]);
    U32 w = F(U32, s, 0x768) & ~0x20000000u;
    if (OLt(dot, 0.0f))
        w |= 0x20000000u;
    F(U32, s, 0x768) = w;
}
