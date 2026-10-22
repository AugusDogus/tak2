#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a4=0
// ppcdiff-run: PPC_ARGS=a4=1
// ppcdiff-run: PPC_ARGS=a4=2
extern "C" {
extern F32 lbl_80378640[];
extern F32 lbl_80378650[];
extern F32 lbl_80378660[];
extern F32 lbl_80378664[];
extern F32 lbl_80378668[];
float fn_8018C46C(float);
float fn_8018C860(float, float);
}
extern "C" int fn_801AB300(void* unused, F32* out, int n, int mode, float a, float b, float c)
{
    int h = (unsigned)n >> 1;
    float f30 = a;
    float f29 = lbl_80378640[0];
    int i25 = (unsigned)((float)h * b * lbl_80378650[0]);
    unsigned u6 = (unsigned)((float)h * c * lbl_80378650[0]);
    int i21 = h - u6;
    float one = lbl_80378660[0];
    float f28 = one / (((float)h - one) * (lbl_80378664[0] - b - c) * lbl_80378650[0]);
    if (f30 == lbl_80378640[0]) f30 = one;
    F32* p31 = out + h;
    F32* p28 = p31;
    int i29 = h;
    for (int i = 0; i < h + 1; i++) {
        float f31;
        if (i <= i25) {
            f31 = lbl_80378640[0];
        } else if (i >= i21 && c != lbl_80378640[0]) {
            f31 = lbl_80378660[0];
        } else {
            switch (mode) {
            case 0:
                f31 = f29 * f30;
                break;
            case 1:
                f31 = f29 * f29 * f30;
                break;
            case 2: {
                float e = fn_8018C46C(f29);
                float d = fn_8018C46C(lbl_80378660[0]);
                f31 = (e - lbl_80378668[0]) / d * f30;
                break;
            }
            case 3: {
                float v = fn_8018C860(f29, f30);
                f31 = v < 0 ? -v : v;
                break;
            }
            }
            f29 = f29 + f28;
        }
        if (f31 > lbl_80378660[0]) f31 = lbl_80378660[0];
        else if (f31 < lbl_80378640[0]) f31 = lbl_80378640[0];
        if (i29 >= 0) *p28 = -f31;
        if (h + i < n) *p31 = f31;
        p31++;
        p28--;
        i29--;
    }
    return 1;
}
