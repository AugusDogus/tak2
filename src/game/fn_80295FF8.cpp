#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D62B4[];
extern F32 lbl_803D5FB8[];
extern const F32 lbl_80383CEC[];
extern const F32 lbl_80383CF0[];
void fn_8029618C(char*, void*, char*, void*, int); // out a2=3 a4=3
}
extern "C" int fn_80295FF8(char* o, int a4, S32* pidx, int flag)
{
    if (flag != 0)
        return 0;
    char* g = lbl_803D62B4;
    int idx = *pidx;
    char* arr1 = F(char*, g, 0x474);
    char* arr2 = F(char*, g, 0x47c);
    int off = idx * 0xc;
    int roff = idx & ~3;
    char* rec = arr1 + off;
    char* dst = arr2 + roff;
    float t1[3];
    float t2[3];
    fn_8029618C(o, t1, rec, t2, a4);
    F(int, arr2, roff) = F(int, o, 0xa4);
    if (F(int, g, 0x5f0) != 0) {
        F32* r2 = (F32*)(rec + 0x18);
        float h = lbl_80383CEC[0];
        float mx = (*(F32*)(arr1 + off) + r2[0]) * h;
        float my = (((F32*)rec)[1] + r2[1]) * h;
        float mz = (((F32*)rec)[2] + r2[2]) * h;
        F32* m = lbl_803D5FB8;
        float d = mz * m[10] + (mx * m[2] + my * m[6]) + m[14];
        float nd = -d;
        float lim1 = F(float, g, 0x5f4);
        if (!(nd <= lim1)) {
            if (!(nd < F(float, g, 0x5f8)))
                return 0;
            float t = (float)(unsigned)F(unsigned char, dst, 3);
            float fade = (nd - lim1) * F(float, g, 0x5fc);
            fade = fade * fade;
            float k = lbl_80383CF0[0] - fade;
            F(unsigned char, dst, 3) = (unsigned)(t * k);
        }
    }
    *pidx = *pidx + 4;
    return 1;
}
