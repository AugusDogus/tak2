#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
static inline void SetIdentity(F32* m)
{
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}
extern "C" void fn_802AD1F0(char* n) {
    if (n) {
        if (!(F(unsigned, n, 0xdc) & 0x400000)) {
            F32* m = (F32*)(n + 0x40);
            SetIdentity(m);
            F(unsigned, n, 0xdc) = F(unsigned, n, 0xdc) | 0xc00000;
        }
    }
    if (F(char*, n, 0xc8)) fn_802AD1F0(F(char*, n, 0xc8));
    if (F(char*, n, 0xcc)) fn_802AD1F0(F(char*, n, 0xcc));
}
