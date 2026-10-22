#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038497C[];
extern const F32 lbl_80384980[];
extern const F32 lbl_80384984[];
extern const F32 lbl_80384988[];
extern const F32 lbl_8038498C[];
extern S32 lbl_803D6BE4;
extern S32 lbl_8040584C;
extern S32 lbl_80405850;
extern S32 lbl_80406060;
extern GP(char) lbl_803DAA34[];
int fn_802B1C34(int);
int fn_802B1D60(int);
void fn_8028ACEC(S32*, F32*);  // out a1=1 a2=1
void fn_8028AD18(void);
void fn_8032182C(void*, void*);   // out a1=20 (GX light object initialised here: uninitialised stack before the call)
void fn_8032181C(void*, float, float, float);
void fn_803215A0(void*, float, float, float, float, float, float);
void fn_8032174C(void*, float, float, int);
void fn_80321838(void*, int);
}
static inline float Clamp(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
extern "C" void fn_802BAEFC(void)
{
    int enabled;
    if (!fn_802B1C34(0x17) && fn_802B1D60(0x17))
        enabled = 0;
    else
        enabled = lbl_803D6BE4;
    if (!enabled)
        return;
    if (lbl_8040584C == 0)
        return;
    int a;
    float f;
    fn_8028ACEC(&a, &f);
    if (a == 0 && lbl_80405850 == 0)
        return;
    lbl_80406060 = 0;
    for (int i = 0; i < lbl_8040584C; i++) {
        char* L = lbl_803DAA34[i];
        unsigned flags = F(unsigned, L, 0);
        if (!(flags & 6))
            continue;
        if (!(flags & 1))
            continue;
        lbl_80406060 = lbl_80406060 | (1 << i);
        unsigned char col[4];
        col[0] = (int)(Clamp(F(float, L, 0x18) * f, lbl_8038497C[0], lbl_80384980[0]) * lbl_80384984[0]);
        col[1] = (int)(Clamp(F(float, L, 0x1c) * f, lbl_8038497C[0], lbl_80384980[0]) * lbl_80384984[0]);
        col[2] = (int)(Clamp(F(float, L, 0x20) * f, lbl_8038497C[0], lbl_80384980[0]) * lbl_80384984[0]);
        col[3] = 0xff;
        char obj[0x50];
        fn_8032182C(obj, col);
        unsigned t = F(unsigned, L, 0) & 6;
        if (t == 2) {
            fn_8032181C(obj, F(float, L, 0x24), F(float, L, 0x28), F(float, L, 0x2c));
            fn_803215A0(obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            fn_8032174C(obj, F(float, L, 0x14), lbl_8038498C[0], 2);
        } else if (t == 4) {
            Vec3f v = F(Vec3f, L, 0x24);
            float len = v.Length();
            v *= lbl_80384980[0] / len;
            v *= lbl_80384988[0];
            fn_8032181C(obj, v.x, v.y, v.z);
            fn_803215A0(obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        }
        fn_80321838(obj, 1 << i);
    }
    fn_8028AD18();
    lbl_80405850 = 0;
}
