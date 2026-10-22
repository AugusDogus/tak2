#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383940[];
extern const F32 lbl_80383944[];
void fn_80283E0C(char*, char*, int, int, char*, char*, char*);
}
extern "C" void fn_80283E0C(char* base, char* n, int a, int b, char* c, char* src, char* r9)
{
    float k1 = lbl_80383940[0];
    float k0 = lbl_80383944[0];
    F32* m = (F32*)n;
    m[0] = k1;
    m[1] = k0;
    m[2] = k0;
    m[3] = k0;
    m[4] = k0;
    m[5] = k1;
    m[6] = k0;
    m[7] = k0;
    m[8] = k0;
    m[9] = k0;
    m[10] = k1;
    m[11] = k0;
    m[12] = k0;
    m[13] = k0;
    m[14] = k0;
    m[15] = k1;
    F32* q = m + 16;
    q[0] = k1;
    q[14] = k0;
    q[1] = k0;
    q[2] = k0;
    q[3] = k0;
    q[4] = k0;
    q[5] = k1;
    q[6] = k0;
    q[7] = k0;
    q[8] = k0;
    q[9] = k0;
    q[10] = k1;
    q[11] = k0;
    q[12] = k0;
    q[13] = k0;
    q[15] = k1;
    F(unsigned, n, 0xdc) = F(unsigned, n, 0xdc) | 0x400000;
    F(unsigned char, n, 0xdc) = 0x20;
    F(unsigned, n, 0xdc) = F(unsigned, n, 0xdc) & 0xff7fffff;
    F(unsigned char, n, 0xdf) = 0;
    if (F(unsigned char, src, 0xc9) == 0)
        F(unsigned, n, 0xdc) = F(unsigned, n, 0xdc) | 0x200000;
    else
        F(unsigned, n, 0xdc) = F(unsigned, n, 0xdc) & 0xffdfffff;
    F(int, n, 0xd4) = 0;
    F(unsigned char, n, 0xde) = F(unsigned char, src, 0xc9);
    F(char*, n, 0xd8) = src;
    F(int, n, 0xd0) = b;
    F(int, n, 0xc0) = a;
    F(int, n, 0xc4) = 0;
    F(int, n, 0xc8) = 0;
    F(int, n, 0xcc) = 0;
    if (F(int, src, 0x80)) {
        char* child = base + (((int)((unsigned)(F(int, src, 0x80) - (int)c) * 0xeeeeeeefu)) >> 4) * 0xe0;
        F(char*, n, 0xc8) = child;
        fn_80283E0C(base, child, (int)n, b, c, (char*)F(int, src, 0x80), src);
    }
    if (F(int, src, 0x84)) {
        char* child = base + (((int)((unsigned)(F(int, src, 0x84) - (int)c) * 0xeeeeeeefu)) >> 4) * 0xe0;
        F(char*, n, 0xcc) = child;
        fn_80283E0C(base, child, a, b, c, (char*)F(int, src, 0x84), r9);
    }
}
