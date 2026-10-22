#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_803D65F4[];
extern char lbl_803D62B4[];
extern const F32 lbl_80383C28[];
extern const F32 lbl_80383C2C[];
extern const F32 lbl_80383C30[];
extern const F32 lbl_80383C34[];
extern const F32 lbl_80383C38[];
extern const F32 lbl_80383C3C[];
extern const F32 lbl_80383C40[];
extern const F32 lbl_80383C50[];
extern const F32 lbl_80406F88[];
char* fn_80275B34(int, int);
float fn_8029243C(int, float);
int fn_80292C40(int, int, int, int, int, int, int, int,
                float, float, float, float, float, float, float, float,
                int, int, int, int,
                float, float, float, float, float, float, float);
void fn_80293540(int, int, float, float);
}
extern "C" int fn_80293114(int id, int unused, int a5, int a6, int a7, int a8, int a9, int a10, unsigned short s1, int s2)
{
    char* e = fn_80275B34(lbl_803D65F4[id], unused);
    float f28 = fn_8029243C(F(unsigned char, e, 0x16), (float)F(unsigned char, e, 0x15) * lbl_80383C28[0]);
    float f30 = (float)F(unsigned short, e, 0x10) * lbl_80383C2C[0];
    int r21 = F(unsigned char, e, 0x12);
    if (!(F(unsigned char, e, 5) & 2)) {
        f30 = fn_8029243C(r21, f30);
        r21 = 0;
    }
    if (F(unsigned char, e, 3) == 0)
        return 0;
    float K3 = lbl_80383C30[0];
    float f4 = (float)F(unsigned char, e, 3) * K3;
    int r12 = F(unsigned char, e, 4);
    if (!(F(unsigned char, e, 5) & 1)) {
        f4 = fn_8029243C(r12, f4);
        r12 = 0;
    }
    float K34 = lbl_80383C34[0];
    float K38 = lbl_80383C38[0];
    int h = fn_80292C40(id, F(unsigned char, e, 2), F(unsigned short, e, 0), a5, a6, a7, a8, r21,
                        (float)F(unsigned char, e, 0x13) * K34, (float)F(unsigned char, e, 0x14) * K34, f30, f4,
                        (float)F(unsigned char, e, 6) * K3, (float)F(unsigned short, e, 0xa) * K38, f28,
                        (float)F(unsigned short, e, 0xc) * K38,
                        r12, a10, s1, s2,
                        (float)F(unsigned short, e, 0xe) * K38, (float)F(unsigned char, e, 0x17) * K3,
                        (float)F(unsigned short, e, 0x18) * K38, (float)F(unsigned short, e, 0x1a) * K38,
                        (float)F(unsigned char, e, 0x1e) * K3, (float)F(unsigned short, e, 0x1c) * K38,
                        (float)F(unsigned char, e, 0x1f) * K3);
    if (!h)
        return 0;
    char* R = F(char*, lbl_803D62B4, 0x430) + (unsigned)(h >> 16) * 0x110;
    if (F(int, R, 0x48) && (F(unsigned char, e, 5) & 4))
        F(unsigned, R, 4) |= 0x20;
    int type = F(unsigned char, e, 2);
    if (type == 1 || type == 4)
        fn_80293540(h, a9, (float)F(unsigned char, e, 7) * lbl_80383C3C[0],
                    (float)F(short, e, 8) * (lbl_80406F88[0] * lbl_80383C40[0] * lbl_80383C50[0]));
    return h;
}
