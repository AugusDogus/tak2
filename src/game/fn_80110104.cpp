// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a1+0x338=0,a1+0x140=0xbf800000,a1+0x25c=0x92100000,0x92100010=0x40000000 PPC_ARGS=f1=-0.5
// ppcdiff-run: --sane PPC_POKE=a1+0x338=0,a1+0x140=0xbf800000,a1+0x25c=0x92100000,0x92100010=0x3f000000 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=a1+0x338=0,a1+0x140=0xbf800000,a1+0x25c=0x92100000,0x92100010=0x40000000 PPC_ARGS=f1=-1.5
// ppcdiff-run: --sane PPC_POKE=a1+0x338=0,a1+0x140=0xbf800000,a1+0x25c=0x92100000,0x92100010=0x40000000 PPC_ARGS=f1=-3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x338=0,a1+0x140=0xbf800000,a1+0x25c=0x92100000,0x92100010=0xc0000000 PPC_ARGS=f1=1.5
// ppcdiff-run: --sane PPC_POKE=a1+0x338=0,a1+0x140=0xbf800000,a1+0x25c=0x92100000,0x92100010=0xbf000000 PPC_ARGS=f1=3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x338=0,a1+0x140=0xbf800000,a1+0x25c=0x92100000,0x92100010=0xc0000000 PPC_ARGS=f1=0.5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
// Sibling of fn_8010FC70: move the low y side of the player's bounds (centre +0x334, extents +0x13c / +0x148) to
// x, clamped against +0x10 of the body box (unlike fn_801107DC, a widening value is taken), then rebuild centre, half extents, their
// negation and the half diagonal. Returns the resulting side.
extern "C" float fn_80110104(char* s, float x)
{
    float cx = F(F32, s, 0x334), cy = F(F32, s, 0x338), cz = F(F32, s, 0x33c);
    float lx = cx + F(F32, s, 0x13c), ly = cy + F(F32, s, 0x140), lz = cz + F(F32, s, 0x144);
    float hx = cx + F(F32, s, 0x148), hy = cy + F(F32, s, 0x14c), hz = cz + F(F32, s, 0x150);
    if (OLe(x, ly)) {
        ly = x;
    } else {
        float m = F(F32, F(GP(char), s, 0x25c), 0x10);
        if (OLe(x, m)) ly = x;
        else if (OGt(ly, m)) return ly;
        else ly = m;
    }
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
    return ly;
}
