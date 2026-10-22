#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct P { S32 k; F32 f4, f8, fc; GP(F32) p10; };
struct O { S32 mode; P p[1]; };
extern "C" {
extern F32 lbl_803D5280[];
extern const F32 lbl_8038A3F4[];
extern const F32 lbl_8038A3F8[];
extern F32 lbl_803A9820[];
void fn_802F3CD8(O*);
void fn_802B3720(int, int);
}
extern "C" void fn_802F3B00(char* o)
{
    float t = lbl_803D5280[0];
    int i = 0;
    int n = *(S32*)(o + 0x50);
    char* p = o;
    if (i < n) {
        do {
            if (!(*(F32*)(p + 4) > t)) {
                *(S32*)p = 3;
                fn_802F3CD8((O*)o);
                *(S32*)(o + 0x50) = *(S32*)(o + 0x50) - 1;
            }
            i++;
            p += 0x14;
        } while (i < *(S32*)(o + 0x50));
    }
    n = *(S32*)(o + 0x50);
    i = 0;
    p = o;
    if (i < n) {
        float k1 = lbl_8038A3F8[0];
        float k2 = lbl_8038A3F4[0];
        do {
            float v;
            if (*(GP(F32)*)(p + 0x10)) {
                v = **(GP(F32)*)(p + 0x10);
            } else {
                float a = *(F32*)(p + 8);
                float r;
                if (a < t)
                    r = (t - a) / (*(F32*)(p + 4) - a);
                else
                    r = k2;
                v = k1 - r;
            }
            *(F32*)(p + 0xc) = v;
            n = *(S32*)(o + 0x50);
            i++;
            p += 0x14;
        } while (i < n);
    }
    if (n > 0) {
        int idx = *(S32*)o;
        float s = *(F32*)(o + 0xc);
        fn_802B3720((int)(lbl_803A9820[idx * 2] * s), (int)(lbl_803A9820[idx * 2 + 1] * s));
    } else
        fn_802B3720(0, 0);
}
