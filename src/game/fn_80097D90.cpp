#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
struct UV { F32 u, v; };
struct Quad { Vec3f p[4]; };
struct QuadUV { UV t[4]; };
extern "C" {
extern GP(char) lbl_8040505C;            // meter description
extern F32 lbl_803D527C;                 // game time
float fn_802AB6B8(void*, void*);         // script value (0..1)
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
void fn_8029F578(int, int, unsigned short, int, Quad*, QuadUV*, unsigned char*);   // set sprite quad; in a5=12 a6=8
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// rotate the quad about the pivot (meter +0x20) with the stored rotation
static inline void Swing(char* g, Quad& q, const volatile F32* R)
{
    for (int i = 0; i < 4; i++) {
        float dy = q.p[i].y - F(F32, g, 0x24), dx = q.p[i].x - F(F32, g, 0x20), dz = q.p[i].z - F(F32, g, 0x28);
        float rx = dz * R[6] + (dx * R[0] + Mulf(dy, R[3]));
        float ry = dz * R[7] + (dx * R[1] + Mulf(dy, R[4]));
        float rz = dz * R[8] + (dx * R[2] + Mulf(dy, R[5]));
        q.p[i].x = rx + F(F32, g, 0x20);
        q.p[i].y = ry + F(F32, g, 0x24);
        q.p[i].z = rz + F(F32, g, 0x28);
    }
}
// Script command: draw the swinging meter. The value (0..1) is mapped to the fill range (meter +0x18..+0x1c); the
// frame quad and the fill quad (top edge and u start at the fill level) swing about the pivot by
// sin(time * +0x10) * +0x14 and go to the two sprites (+0x30, +0x34). Screen units 512 x 448.
extern "C" void fn_80097D90(void* a, void* b)
{
    float v = fn_802AB6B8(a, b);
    if (!OGe(v, 0.0f))
        v = 0.0f;
    else if (!OLe(v, 1.0f))
        v = 1.0f;
    char* g = lbl_8040505C;
    if (g == 0)
        return;
    float hi = F(F32, g, 0x1c), lo = F(F32, g, 0x18), freq = F(F32, g, 0x10);
    float fill = v * (hi - lo) + lo;
    if (!OGe(fill, lo))
        fill = lo;
    else if (!OLe(fill, hi))
        fill = hi;
    float ang = Mulf(fn_8018D424(Mulf(lbl_803D527C, freq)), F(F32, g, 0x14));
    float sn = fn_8018D424(ang), cs = fn_8018D25C(ang);
    F32 rs[9];
    rs[4] = cs; rs[3] = -sn; rs[0] = cs; rs[1] = sn; rs[2] = 0.0f; rs[5] = 0.0f; rs[6] = 0.0f; rs[7] = 0.0f; rs[8] = 1.0f;
    const volatile F32* R = rs;
    const float kx = 0.001953125f, ky = 0.0022321429569274187f;
    PORT_TEMP0(Quad, q);
    PORT_TEMP0(QuadUV, t);
    {
        float gx = F(F32, g, 0), gy = F(F32, g, 4);
        float x0 = Mulf(gx, kx);
        float y0 = Mulf(gy, ky);
        float x1 = Mulf(gx + F(F32, g, 8), kx);
        float y1 = Mulf(gy + F(F32, g, 0xc), ky);
        q.p[0].x = x0; q.p[0].y = y0; q.p[0].z = 0.0f;
        q.p[1].x = x1; q.p[1].y = y0; q.p[1].z = 0.0f;
        q.p[2].x = x1; q.p[2].y = y1; q.p[2].z = 0.0f;
        q.p[3].x = x0; q.p[3].y = y1; q.p[3].z = 0.0f;
        t.t[0].u = 0.0f; t.t[0].v = 0.0f;
        t.t[1].u = 0.0f; t.t[1].v = 1.0f;
        t.t[2].u = 1.0f; t.t[2].v = 1.0f;
        t.t[3].u = 1.0f; t.t[3].v = 0.0f;
    }
    Swing(g, q, R);
    fn_8029F578(F(S32, g, 0x30), 0x8000, 0x1ffe, 0x108, &q, &t, 0);
    {
        float gx = F(F32, g, 0), gy = F(F32, g, 4), gh = F(F32, g, 0xc);
        float x0 = Mulf(gx, kx);
        float yt = Mulf(gh * fill + gy, ky);
        float x1 = Mulf(gx + F(F32, g, 8), kx);
        float y1 = Mulf(gy + gh, ky);
        q.p[0].x = x0; q.p[0].y = yt; q.p[0].z = 0.0f;
        q.p[1].x = x1; q.p[1].y = yt; q.p[1].z = 0.0f;
        q.p[2].x = x1; q.p[2].y = y1; q.p[2].z = 0.0f;
        q.p[3].x = x0; q.p[3].y = y1; q.p[3].z = 0.0f;
        t.t[0].u = fill; t.t[0].v = 0.0f;
        t.t[1].u = fill; t.t[1].v = 1.0f;
        t.t[2].u = 1.0f; t.t[2].v = 1.0f;
        t.t[3].u = 1.0f; t.t[3].v = 0.0f;
    }
    Swing(g, q, R);
    fn_8029F578(F(S32, g, 0x34), 0x8000, 0x1fff, 0x108, &q, &t, 0);
}
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=-1.0
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=2.0
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=0.25
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=1.0
// ppcdiff-run: PPC_POKE=0x8040505C=0
