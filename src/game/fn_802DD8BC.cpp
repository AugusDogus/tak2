#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; void Set(float a, float b, float c) { x = a; y = b; z = c; } };
extern "C" {
extern F32 lbl_80389BB8[];
extern F32 lbl_80389BBC[];
extern F32 lbl_80389BC0[];
extern F32 lbl_80389BC4[];
extern F32 lbl_80389BC8[];
extern F32 lbl_80389BCC[];
extern F32 lbl_80389BD0[];
void* memset(void*, int, unsigned);
void fn_802DD9C8(void*, char*);
}
extern "C" void fn_802DD8BC(void* a, char* o) {
    memset(o, 0, 0x74c);
    char* p = o + 0x1d8;
    int n = 6;
    float k1 = lbl_80389BB8[0], k2 = lbl_80389BBC[0], k3 = lbl_80389BC0[0], k4 = lbl_80389BC4[0];
    float k5 = lbl_80389BC8[0], k6 = lbl_80389BCC[0], k7 = lbl_80389BD0[0];
    F(float, o, 0x60) = k1;
    F(float, o, 0x64) = k1;
    ((V3*)(o + 0xa0))->Set(k2, k1, k2);
    F(int, o, 0xb8) = 100;
    F(float, o, 0xbc) = k1;
    F(int, o, 0x9c) = 255;
    F(float, o, 0xc8) = k4;
    F(float, o, 0xcc) = k5;
    F(float, o, 0xd4) = k6;
    F(float, o, 0xd8) = k7;
    F(float, o, 0xdc) = k3;
    F(int, o, 0x84) = 1;
    F(int, o, 0xac) = 100;
    F(int, o, 0xb0) = 100;
    F(int, o, 0xb4) = 100;
    F(float, o, 0xc0) = k3;
    F(int, o, 0x68) = 255;
    F(int, o, 0x6c) = 255;
    F(int, o, 0x70) = 255;
    F(int, o, 0x74) = 255;
    F(int, o, 0x90) = 255;
    F(int, o, 0x94) = 255;
    F(int, o, 0x98) = 255;
    F(int, o, 0x80) = 1;
    do {
        fn_802DD9C8(a, p);
        p += 0xe8;
    } while (--n);
}
