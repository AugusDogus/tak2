#include "port/types.h"
extern "C" void fn_802BE39C(int a, int b, int c, void* m, int z);
extern "C" const float lbl_803849AC[]; extern "C" const float lbl_803849B0[];
struct T { F32 f[16]; T() {} };
extern "C" void fn_802BE2F8(int a, int u, int b, int c) {
    T m[8];
    float one = lbl_803849AC[0];
    float zero = lbl_803849B0[0];
    for (int i = 0; i < 8; i++) {
        F32* p = m[i].f;
        p[0] = one; p[1] = zero; p[2] = zero; p[3] = zero;
        p[4] = zero; p[5] = one; p[6] = zero; p[7] = zero;
        p[8] = zero; p[9] = zero; p[10] = one; p[11] = zero;
        p[12] = zero; p[13] = zero; p[14] = zero; p[15] = one;
    }
    fn_802BE39C(a, b, c, m, 0);
}
