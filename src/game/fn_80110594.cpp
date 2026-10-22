// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x40000000 PPC_ARGS=f1=-0.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x3f000000 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x40000000 PPC_ARGS=f1=-1.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x40000000 PPC_ARGS=f1=-3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0xc0000000 PPC_ARGS=f1=1.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0xbf000000 PPC_ARGS=f1=3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0xc0000000 PPC_ARGS=f1=0.5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
// Sibling of fn_8010FC70: move the high z side of the player's bounds (centre +0x334, extents +0x13c / +0x148) to
// x, clamped against +4 of the body box, then rebuild centre, half extents, their
// negation and the half diagonal. Returns the resulting side.
extern "C" float fn_80110594(char* s, float x)
{
    float cx = F(F32, s, 0x334), cy = F(F32, s, 0x338), cz = F(F32, s, 0x33c);
    float lx = cx + F(F32, s, 0x13c), ly = cy + F(F32, s, 0x140), lz = cz + F(F32, s, 0x144);
    float hx = cx + F(F32, s, 0x148), hy = cy + F(F32, s, 0x14c), hz = cz + F(F32, s, 0x150);
    if (OGe(x, hz)) {
        hz = x;
    } else {
        float m = F(F32, F(GP(char), s, 0x25c), 4);
        if (OGe(x, m)) hz = x;
        else if (OLt(hz, m)) return hz;
        else hz = m;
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
    return hz;
}
