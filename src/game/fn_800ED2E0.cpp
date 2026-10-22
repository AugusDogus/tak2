// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_800ECCD0=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=1
// ppcdiff-run: --sane PPC_RETSEQ=fn_800ECCD0=0/1
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0x40000000,a1+0x94=0x41200000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0x40000000,a1+0x94=0xc1200000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0x40000000,a1+0x94=0x3f800000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0xc0000000,a1+0x94=0x41200000,a1+0x24=0x3f800000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
int fn_800ECCD0(char* s, char* hit, float a, float b, float c, float d);
}
// Side contact test of a wheel/slider (s) writing a contact record (hit): kind 7, side sign +0x94. First the test
// runs at the side offset (side * +0x24, limited to +-(+0x40) when that is positive) minus +0x194; if that misses, at
// the height `a` reduced by the side reach and +0xa0; if both miss, a default contact is built (normal from the
// frame +0x168 scaled by +0x158, direction -(+0x1a4, 0, +0x1ac), flag 0x10) and 0 is returned. On a hit 1 is
// returned and the contact height +0x160 is `a` minus the hit depth. +0x15c and +0x164 are set either way.
extern "C" int fn_800ED2E0(char* s, char* hit, float a, float b)
{
    F(U8, hit, 0x28) = 7;
    F(F32, hit, 0x24) = F(F32, s, 0x94);
    float lim = F(F32, s, 0x40);
    float t = F(F32, s, 0x94) * F(F32, s, 0x24);
    float na = -F(F32, s, 0x18c);
    if (!OLt(lim, 0.0f)) {
        if (!OLe(t, lim)) t = lim;
        else if (!OGe(t, -lim)) t = -lim;
    }
    if (fn_800ECCD0(s, hit, na, t - F(F32, s, 0x194), 0.0f, b) == 0) {
        float side = F(F32, s, 0x94);
        float d = a - side * (F(F32, s, 0x28) + F(F32, s, 0x150));
        if (!OLt(side, 0.0f)) d = d - F(F32, s, 0xa0);
        else d = d + F(F32, s, 0xa0);
        float p = (F(F32, s, 0x198) + F(F32, s, 0x1a4)) * F(F32, s, 0x1b0) - F(F32, s, 0x18c) * F(F32, s, 0x1bc);
        if (fn_800ECCD0(s, hit, p, d / F(F32, s, 0x24), 0.0f, b) == 0) {
            volatile float zero = 0.0f;
            float y = F(F32, s, 0x158);
            F(F32, hit, 0x18) = 0.0f;
            F(F32, hit, 0x20) = 0.0f;
            F(F32, hit, 0x1c) = y;
            float x = zero;
            F32* m = (F32*)(s + 0x168);
            float ox = x * m[0] + y * m[1];
            float oy = x * m[3] + y * m[4];
            float oz = x * m[6] + y * m[7];
            F(F32, hit, 0xc) = ox;
            F(F32, hit, 0x14) = oz;
            F(F32, hit, 0x10) = oy;
            float dz = -F(F32, s, 0x1ac), dx = -F(F32, s, 0x1a4);
            F(F32, hit, 4) = 0.0f;
            F(F32, hit, 0) = dx;
            F(U8, hit, 0x28) = F(U8, hit, 0x28) | 0x10;
            F(F32, hit, 8) = dz;
            F(S32, s, 0x15c) = 1;
            float h = F(F32, s, 0x28) + F(F32, s, 0x150);
            F(F32, s, 0x160) = a;
            F(F32, s, 0x164) = h;
            return 0;
        }
    }
    F(S32, s, 0x15c) = 1;
    float depth = F(F32, hit, 0x20) * F(F32, s, 0x24);
    float h = F(F32, s, 0x28) + F(F32, s, 0x150);
    F(F32, s, 0x160) = a - depth;
    F(F32, s, 0x164) = h;
    return 1;
}
