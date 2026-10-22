// ppcdiff-plain: off random grid sizes (+0x94 x +0x98 cells, +0x120 layers) loop past the step limit; steered 2x3 grid with 2 layers below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=1,0x810000d0=0,0x82000008=0,0x8200000c=0x83000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=1,0x810000d0=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=1,0x810000d0=1,0x81000120=0
#include "port/types.h"
// ppcdiff-plain: off random grid sizes (+0x94 x +0x98 cells, +0x120 layers) loop past the step limit; steered 2x3 grid with 2 layers below
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const F32 lbl_8038A0CC[];
extern const F32 lbl_8038A0D0[];
extern const F32 lbl_8038A0E0[];
extern const F32 lbl_8038A0E4[];
extern const F32 lbl_80406F6C[];
int fn_8030C594(void);
}
static inline float Rand01(float inv, float k)
{
    return (float)(int)(unsigned short)fn_8030C594() * inv * k;
}
extern "C" void fn_802E4A30(char* o)
{
    float K0 = lbl_8038A0CC[0];
    Vec3f up(K0, K0, lbl_8038A0D0[0]);
    int idx = 0;
    if (F(S32, o, 0x364) != 0 && F(S32, o, 0xd0) == 0) {
        int n = F(S32, o, 0x94) * F(S32, o, 0x98);
        F(GP(char), o, 0x370) = PORT_NEW_ARR(char, n * 12);
        idx = 0;
    }
    int off = 0;
    for (int j = 0; j < F(S32, o, 0x98); j++) {
        for (int i = 0; i < F(S32, o, 0x94); i++) {
            char* cell = F(GP(char), o, 0x90) + (j * F(S32, o, 0x94) + i) * 0xe0;
            float fj = (float)j;
            float fi = (float)i;
            Vec3f pos(fi * F(F32, o, 0x9c), fj * F(F32, o, 0xa0), K0);
            F(Vec3f, cell, 0x4c) = pos;
            float r0 = Rand01(lbl_8038A0E0[0], lbl_80406F6C[0]);
            float r1 = Rand01(lbl_8038A0E0[0], lbl_80406F6C[0]);
            float r2 = Rand01(lbl_8038A0E0[0], lbl_80406F6C[0]);
            F(F32, cell, 0x88) = r0;
            F(F32, cell, 0x8c) = r1;
            F(F32, cell, 0x90) = r2;
            F(F32, cell, 0xd0) = K0;
            F(F32, cell, 0xd4) = K0;
            F(F32, cell, 0xd8) = K0;
            F(F32, cell, 0xdc) = K0;
            for (int k = 0; k < F(S32, o, 0x120); k++) {
                float a = F(F32, o, 0x12c + k * 0x60);
                float b = F(F32, o, 0x130 + k * 0x60);
                float u = fi / (float)(F(S32, o, 0x94) - 1);
                float v = fj / (float)(F(S32, o, 0x98) - 1);
                float o0 = u * a - a * lbl_8038A0E4[0];
                float o1 = v * b - b * lbl_8038A0E4[0];
                F(F32, cell, 0x58 + k * 8) = o0;
                F(F32, cell, 0x5c + k * 8) = o1;
                F(F32, cell, 0x94 + k * 8) = Rand01(lbl_8038A0E0[0], lbl_80406F6C[0]);
                F(F32, cell, 0x98 + k * 8) = Rand01(lbl_8038A0E0[0], lbl_80406F6C[0]);
            }
            if (F(S32, o, 0x364) != 0 && F(S32, o, 0xd0) == 0) {
                char* slot = F(GP(char), o, 0x370) + off;
                idx++;
                off += 12;
                GP(char)* tab = (GP(char)*)(cell + 8);
                for (int m = 0; m < 2; m++) {
                    if (tab[m] == 0) {
                        tab[m] = slot;
                        break;
                    }
                }
                for (int m = 0; m <= 1; m++) {
                    if (tab[m])
                        *(Vec3f*)tab[m] = up;
                }
            }
        }
    }
}
