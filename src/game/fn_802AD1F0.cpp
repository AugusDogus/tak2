#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" const float lbl_803842E4[]; extern "C" const float lbl_803842E8[];
extern "C" void fn_802AD1F0(char* n) {
    if (n) {
        if (!(F(unsigned, n, 0xdc) & 0x400000)) {
            float one = lbl_803842E4[0];
            float zero = lbl_803842E8[0];
            F32* m = (F32*)(n + 0x40);
            m[0] = one;
            m[15] = one;
            m[14] = zero; m[1] = zero; m[2] = zero; m[3] = zero; m[4] = zero;
            m[5] = one;
            m[6] = zero; m[7] = zero; m[8] = zero; m[9] = zero;
            m[10] = one;
            m[11] = zero; m[12] = zero; m[13] = zero;
            F(unsigned, n, 0xdc) = F(unsigned, n, 0xdc) | 0xc00000;
        }
    }
    if (F(char*, n, 0xc8)) fn_802AD1F0(F(char*, n, 0xc8));
    if (F(char*, n, 0xcc)) fn_802AD1F0(F(char*, n, 0xcc));
}
