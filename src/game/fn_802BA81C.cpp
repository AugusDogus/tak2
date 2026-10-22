#include "port/types.h"
extern "C" { extern S32 lbl_8040584C; extern GP(char) lbl_803DAA34[4]; extern F32 lbl_803D5FB8[16]; }
extern "C" void fn_802BA81C(char* o) {
    int n = lbl_8040584C;
    if (n <= 3) {
        unsigned fl = *(U32*)o;
        if (fl & 1) {
            if (fl & 6) {
                lbl_803DAA34[n] = o;
                F32* m = lbl_803D5FB8;
                float y = *(F32*)(o + 8);
                float x = *(F32*)(o + 4);
                float z = *(F32*)(o + 0xc);
                float rx = x * m[0] + y * m[4] + z * m[8];
                float ry = x * m[1] + y * m[5] + z * m[9];
                float rz = x * m[2] + y * m[6] + z * m[10];
                *(F32*)(o + 0x24) = rx;
                *(F32*)(o + 0x2c) = rz;
                *(F32*)(o + 0x28) = ry;
                lbl_8040584C = n + 1;
            }
        }
    }
}
