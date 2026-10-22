// ppcdiff-run: PPC_POKE=a1+0x410=0
// ppcdiff-run: PPC_POKE=a1+0x410=1
// ppcdiff-run: PPC_POKE=a1+0x410=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x410=0,a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x410=0,a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a2+0=0x40a00000,a2+4=0xbf800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
float fn_801CDFCC(S32* seed, float lo, float hi);
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline void Jolt(char* s, int off, float lo, float hi)
{
    float r = fn_801CDFCC(&lbl_80405F88, lo, hi);
    F(F32, s, off) = F(F32, s, off) + r;
}
// A hit on a rail-mounted platform (s) at point p: its four sway terms get random jolts and, unless it is locked
// (s+0x410), its roll speed (s+0x56c) a random kick of 0.5..1.5 whose sign depends on the side of the rail
// (ends s+0x418 / s+0x424, side normal s+0x430) the point lies on; bit 0x80000000 of s+0x768 marks the hit.
extern "C" void fn_800A5068(char* s, Vec3f* p)
{
    Jolt(s, 0x490, -3.0f, 2.0f);
    Jolt(s, 0x494, -2.0f, 3.0f);
    Jolt(s, 0x520, -3.0f, 2.0f);
    Jolt(s, 0x524, -2.0f, 3.0f);
    if (F(S32, s, 0x410) == 0) {
        float r = fn_801CDFCC(&lbl_80405F88, 0.5f, 1.5f);
        float ax = F(F32, s, 0x418);
        float dy = F(F32, s, 0x428) - F(F32, s, 0x41c), dz = F(F32, s, 0x42c) - F(F32, s, 0x420), dx = F(F32, s, 0x424) - ax;
        float px = p->x, py = p->y, pz = p->z;
        float wx = px - ax, wy = py - F(F32, s, 0x41c), wz = pz - F(F32, s, 0x420);
        float t = (Mulf(wx, dx) + Mulf(wy, dy) + Mulf(wz, dz)) / (Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
        float cx = ax + Mulf(dx, t), cz = F(F32, s, 0x420) + Mulf(dz, t), cy = F(F32, s, 0x41c) + Mulf(dy, t);
        float ox = px - cx, oz = pz - cz, oy = py - cy;
        float dot = Mulf(F(F32, s, 0x430), ox) + Mulf(F(F32, s, 0x434), oy) + Mulf(F(F32, s, 0x438), oz);
        if (!OLt(dot, 0.0f))
            r = -r;
        F(F32, s, 0x56c) = F(F32, s, 0x56c) + r;
    }
    F(U32, s, 0x768) = F(U32, s, 0x768) | 0x80000000u;
}
