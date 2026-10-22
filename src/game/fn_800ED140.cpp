// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=0,a1+0x140=0x3a83126f,a1+0x148=0x3a83126f PPC_ARGS=f2=0.5
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=0,a1+0x140=0x447a0000,a1+0x148=0x447a0000,a1+0x24=0x3f800000,a1+0x158=0x3f800000 PPC_ARGS=f2=5.0
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=1,a1+0x1c8=0xbf800000
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=1,a1+0xac=0,a1+0x1c8=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xa8=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
// End contact of a wheel/slider (s) at height a, writing a contact record (hit) of kind 6 for side +0x1c8: the
// local contact point is (a mix of +0x198 / +0x1a4 / +0x18c, +0x158, the height reduced by the side reach and
// +0xa0, over +0x24). Without the +0xa8 / +0xac flags the point must lie within the ellipse +0x140 / +0x148
// widened by b, else 0 is returned. Otherwise the point is turned by the frame +0x168 (hit +0xc), the direction
// (+0x198, 0, height / +0x1b8 - +0x1ac) and the side are stored and 1 is returned.
extern "C" int fn_800ED140(char* s, char* hit, float a, float b)
{
    F(U8, hit, 0x28) = 6;
    float side = F(F32, s, 0x1c8);
    float d = a - side * (F(F32, s, 0x28) + F(F32, s, 0x150));
    if (!OLt(side, 0.0f)) d = d - F(F32, s, 0xa0);
    else d = d + F(F32, s, 0xa0);
    F(F32, hit, 0x18) = (F(F32, s, 0x198) + F(F32, s, 0x1a4)) * F(F32, s, 0x1b0) - F(F32, s, 0x18c) * F(F32, s, 0x1bc);
    float y = F(F32, s, 0x158);
    F(F32, hit, 0x1c) = y;
    float reach = y + b;
    float q = d / F(F32, s, 0x24);
    F(F32, hit, 0x20) = q;
    float u = F(F32, hit, 0x18) / F(F32, s, 0x140);
    float v = q / F(F32, s, 0x148);
    if (F(S32, s, 0xa8) == 0 && F(S32, s, 0xac) == 0 && !OLe(u * u + v * v, reach * reach)) return 0;
    F32* m = (F32*)(s + 0x168);
    float x = F(F32, hit, 0x18), yy = F(F32, hit, 0x1c), z = F(F32, hit, 0x20);
    float ox = z * m[2] + (x * m[0] + yy * m[1]);
    float oy = z * m[5] + (x * m[3] + yy * m[4]);
    float oz = z * m[8] + (x * m[6] + yy * m[7]);
    F(F32, hit, 0xc) = ox;
    F(F32, hit, 0x14) = oz;
    F(F32, hit, 0x10) = oy;
    F(F32, hit, 4) = 0.0f;
    F(F32, hit, 0) = F(F32, s, 0x198);
    F(F32, hit, 8) = F(F32, hit, 0x20) / F(F32, s, 0x1b8) - F(F32, s, 0x1ac);
    F(F32, hit, 0x24) = F(F32, s, 0x1c8);
    return 1;
}
