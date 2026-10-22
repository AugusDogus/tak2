// ppcdiff-plain: off random list counts (o+0x2d4 count, node child counts) run the loops past the step limit; steered scenes below
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=0 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00010000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=1,0x803D6A94=4,a1+0x2dc=1
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=0 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=1,0x803D6A94=4,a1+0x2dc=1
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x42c80000,a1+0x2c8=0,a1+0x2cc=0,0x803D6A98=2,a1+0x2dc=0
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=3
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x42c80000,a1+0x2c8=0,a1+0x2cc=0,0x803D6A98=4,0x803D6B38=0x3f800000,0x803D6AAC=0,0x803D6AB0=0
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_SEEDSTUB=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=1,0x803D6A94=0,0x82000084=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00000000,0x803D6A98=0
#include "port/types.h"
// ppcdiff-plain: off random list counts (o+0x2d4 count, node child counts) run the loops past the step limit; steered scenes below
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_803D6A08[];
extern char lbl_803D6AA8[];
extern const F32 lbl_80383F20[];
char* fn_80275B34(void*, int);
void fn_80282FFC(void*, int);
void fn_802720AC(void*);
int fn_80271F2C(void*, int);
void fn_8028308C(void*, int);
void fn_801BDB48(void*, int, float);
}
static inline int Inside(char* B, const Vec3f& p)
{
    const F32* M = F(GP(const F32), B, 0x20);
    Vec3f a = F(Vec3f, F(GP(char), B, 0x24), 0);
    Vec3f d(p.x - a.x, p.y - a.y, p.z - a.z);
    Vec3f l(d.x * M[0] + d.y * M[1] + d.z * M[2], d.x * M[3] + d.y * M[4] + d.z * M[5], d.x * M[6] + d.y * M[7] + d.z * M[8]);
    const F32* mn = (const F32*)(B + 4);
    const F32* mx = (const F32*)(B + 0x10);
    return !(l.x < mn[0]) && !(l.x > mx[0]) && !(l.y < mn[1]) && !(l.y > mx[1]) && !(l.z < mn[2]) && !(l.z > mx[2]);
}
extern "C" void fn_8029CDB4(char* o, int flag)
{
    char* L = F(GP(char), o, 0x2d4);
    if (!L)
        return;
    for (int i = 0; i < F(U16, L, 0);) {
        char* n = fn_80275B34(L, i);
        i++;
        fn_80282FFC(n, 0);
        L = F(GP(char), o, 0x2d4);
    }
    int mode = F(S32, lbl_803D6A08, 0x90);
    int c = 0;
    if (mode == 1)
        c = (F(U32, lbl_803D6A08, 0x8c) >> 2) & 1;
    else if (mode == 2)
        c = 1;
    if (c) {
        if (F(S32, o, 0x2dc)) {
            fn_802720AC(o + 0x98);
            L = F(GP(char), o, 0x2d4);
            for (int i = 0; i < F(U16, L, 0);) {
                char* n = fn_80275B34(L, i);
                if (fn_80271F2C(n, 0))
                    fn_80282FFC(n, 1);
                L = F(GP(char), o, 0x2d4);
                i++;
            }
        } else {
            L = F(GP(char), o, 0x2d4);
            for (int i = 0; i < F(U16, L, 0);) {
                char* n = fn_80275B34(L, i);
                i++;
                fn_80282FFC(n, 1);
                L = F(GP(char), o, 0x2d4);
            }
        }
    }
    int any = 0;
    L = F(GP(char), o, 0x2d4);
    if (F(U16, L, 0) - 1 > 0) {
        for (int i = 0; i < F(U16, F(GP(char), o, 0x2d4), 0) - 1;) {
            char* n = fn_80275B34(F(GP(char), o, 0x2d4), i);
            int next = i + 1;
            if (!(F(U32, n, 0x84) & 1)) {
                char* B = F(GP(char), n, 0x38);
                int in = Inside(B, F(Vec3f, o, 0x2c4));
                if (F(S32, lbl_803D6A08, 0x90) == 4) {
                    Vec3f q(F(F32, lbl_803D6A08, 0xa0), F(F32, lbl_803D6AA8, 4), F(F32, lbl_803D6AA8, 8));
                    in = Inside(F(GP(char), n, 0x38), q);
                    fn_801BDB48(lbl_803D6AA8, 6, lbl_80383F20[0]);
                }
                if (in) {
                    fn_80282FFC(n, 1);
                    any = 1;
                    if (F(S32, lbl_803D6A08, 0x90) > 2)
                        fn_8028308C(n, 6);
                    for (unsigned j = 0; j < F(U32, n, 0x90); j++) {
                        char* ch = F(GP(char), n, 0x94 + j * 8);   // child records are inline at +0x94 (8 bytes each)
                        fn_80282FFC(ch, 1);
                        if (F(S32, lbl_803D6A08, 0x90) > 2)
                            fn_8028308C(ch, 5);
                    }
                }
            }
            i = next;
        }
    }
    if (any == 0 && flag != 0) {
        fn_802720AC(o + 0x98);
        L = F(GP(char), o, 0x2d4);
        for (int i = 0; i < F(U16, L, 0);) {
            char* n = fn_80275B34(L, i);
            if (fn_80271F2C(n, 0))
                fn_80282FFC(n, 1);
            L = F(GP(char), o, 0x2d4);
            i++;
        }
    }
}
