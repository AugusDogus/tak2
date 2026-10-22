#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D62B4[];
extern F32 lbl_80406058;
extern const F32 lbl_80383C0C[];
extern const F32 lbl_80383C10[];
extern const F32 lbl_80383C14[];
extern const F32 lbl_80383C18[];
extern const F32 lbl_80383C1C[];
char* fn_8028D6C4(int);
float fn_801CDF9C(float x, F32* p);
void fn_802935D0(int);
}
extern "C" int fn_80292C40(int id, unsigned type, int sample, int p6, int p7, int p8, int p9, int p10,
                           float f24, float f27, float f31, float f26, float f28, float f29, float f25, float f30,
                           int s0, int s1, unsigned short s2, int s3,
                           float t0, float t1, float t2, float t3, float t4, float t5, float t6)
{
    int r21 = F(int, lbl_803D62B4, 0x588);
    F(int, lbl_803D62B4, 0x588) = 0;
    int r20 = F(int, lbl_803D62B4, 0x584);
    F(int, lbl_803D62B4, 0x584) = 0;
    char* h = fn_8028D6C4(s2);
    if (!h)
        return 0;
    F(int, h, 8) = id;
    F(unsigned, h, 4) = (F(unsigned, h, 4) & ~7u) | (type & 0xffff) | 0x100;
    if (s3 != -1)
        F(unsigned, h, 4) = F(unsigned, h, 4) | (0x1000u << s3);
    F(short, h, 0xc) = sample;
    F(int, h, 0x10) = p6;
    F(float, h, 0x6c) = f31;
    F(float, h, 0x68) = fn_801CDF9C(f31, &lbl_80406058);
    F(float, h, 0x70) = f28;
    F(float, h, 0x80) = f29;
    F(float, h, 0xa8) = f31;
    F(int, h, 0xac) = p10;
    F(float, h, 0x90) = f26;
    float K = lbl_80383C0C[0];
    F(int, h, 0x94) = s0;
    F(char*, h, 0x9c) = h + 0x98;
    F(float, h, 0xa0) = K;
    F(char*, h, 0xa4) = h + 0xa0;
    F(int, h, 0xbc) = r20;
    F(int, h, 0xc0) = r21;
    F(float, h, 0x8c) = f25;
    F(float, h, 0x98) = K;
    F(float, h, 0x88) = t0;
    F(int, h, 0xc4) = 0;
    F(int, h, 0x10c) = 0;
    F(float, h, 0x84) = f30;
    if (!(f30 < lbl_80383C10[0]))
        F(float, h, 0x84) = lbl_80383C14[0];
    F(float, h, 0xc8) = t1;
    F(float, h, 0xcc) = lbl_80383C18[0];
    F(float, h, 0xf8) = t2;
    F(float, h, 0xfc) = t3;
    F(float, h, 0x100) = t4;
    F(float, h, 0x104) = t5;
    F(float, h, 0x108) = t6;
    fn_802935D0(F(int, h, 0));
    F(int, h, 0x48) = 0;
    F(int, h, 0x4c) = 0;
    int clearFlag = s1;
    int body = 0;
    if (type > 3) {
        if (type == 5) {
            F(unsigned, h, 4) = F(unsigned, h, 4) | 0x800;
            clearFlag = 0;
            F(float, h, 0x20) = lbl_80383C18[0];
            F(float, h, 0x60) = lbl_80383C1C[0];
            F(float, h, 0x64) = lbl_80383C1C[0];
        } else if (type < 5) {
            F(int, h, 0x48) = p7;
            F(float, h, 0x60) = f24;
            F(float, h, 0x64) = f27;
        } else if (type == 6)
            body = 1;
    } else if (type >= 2) {
        F(int, h, 0x48) = p7;
        F(unsigned, h, 4) = F(unsigned, h, 4) | 0x20;
        F(float, h, 0x60) = f24;
        F(float, h, 0x64) = f27;
    } else
        body = 1;
    if (body) {
        if (p8) {
            F(int, h, 0x4c) = p8;
            if (p9) {
                F(unsigned, h, 4) = F(unsigned, h, 4) | 8;
            } else {
                Vec3f v = *(Vec3f*)p8;
                F(float, h, 0x5c) = v.Length();
                F(Vec3f, h, 0x50) = *(Vec3f*)p8;
                Vec3f w = F(Vec3f, h, 0x50);
                float len = w.Length();
                if (!IsZero(len, lbl_80383C0C[0])) {
                    float inv = lbl_80383C0C[0] / len;
                    Vec3f nv = w * inv;
                    F(Vec3f, h, 0x50) = nv;
                }
            }
        }
        if (p7) {
            F(int, h, 0x48) = p7;
            F(float, h, 0x60) = lbl_80383C1C[0];
            F(float, h, 0x64) = f27;
        }
    }
    if (clearFlag) {
        F(Vec3f, h, 0x14) = *F(Vec3f*, h, 0x10);
        F(char*, h, 0x10) = h + 0x14;
        F(unsigned, h, 4) = F(unsigned, h, 4) | 0x10;
        F(int, h, 0x48) = 0;
        float one = lbl_80383C1C[0];
        F(float, h, 0x64) = one;
        F(unsigned, h, 4) = F(unsigned, h, 4) & ~0x20u;
        F(float, h, 0x70) = one;
        F(float, h, 0x60) = one;
    }
    return F(int, h, 0);
}
