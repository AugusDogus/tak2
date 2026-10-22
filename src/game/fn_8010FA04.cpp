// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
static inline float Lo(float a, float b) { return OGe(a, b) ? b : a; }
static inline float Hi(float a, float b) { return OLe(a, b) ? b : a; }
// Bounds of a player from its two body boxes (float arrays behind +0x2a0 and +0x25c: [0] = half width, [2]/[1] and
// [4]/[3] the z and y ranges): the union box's centre goes to +0x334, its half extents to +0x148, their negation to
// +0x13c and the half diagonal to +0x154.
extern "C" void fn_8010FA04(char* s)
{
    F32* a = F(GP(F32), s, 0x2a0);
    F32* b = F(GP(F32), s, 0x25c);
    float lx = Lo(-a[0], -b[0]), ly = Lo(a[4], b[4]), lz = Lo(a[2], b[2]);
    float hx = Hi(a[0], b[0]), hy = Hi(a[3], b[3]), hz = Hi(a[1], b[1]);
    F(F32, s, 0x334) = (lx + hx) * 0.5f;
    F(F32, s, 0x338) = (ly + hy) * 0.5f;
    F(F32, s, 0x33c) = (lz + hz) * 0.5f;
    float ex = (hx - lx) * 0.5f, ey = (hy - ly) * 0.5f, ez = (hz - lz) * 0.5f;
    F(F32, s, 0x148) = ex;
    F(F32, s, 0x14c) = ey;
    F(F32, s, 0x150) = ez;
    F(F32, s, 0x13c) = -ex;
    F(F32, s, 0x140) = -ey;
    F(F32, s, 0x144) = -ez;
    F(F32, s, 0x154) = fn_8018CF54(ex * ex + ey * ey + ez * ez);
}
