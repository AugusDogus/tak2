#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_803D6D48;
extern GP(char) lbl_804057E4;
extern char lbl_803D6148[];
extern F32 lbl_803D5FB8[];
extern F32 lbl_803D6038[];
extern char lbl_803A9380[];
extern char lbl_80405834[];
extern char lbl_803D6D1C[];
extern const F32 lbl_80383F4C[];
extern const F32 lbl_80383F50[];
void fn_8020C6D4(Vec3f*, void*, void*, void*);  // out a1=3
void fn_8000FBA0(F32*, F32*);
void fn_802BA2C4(int);
void fn_802B973C(void*);
void fn_802B8B64(int, int, int);
void fn_802B8BAC(int, int, int, U16*, U16*, int);  // out a4=1 a5=1
void fn_802B39F8(int, void*, F32*);  // in a3=4
void fn_802BA0AC(int, int, int, int);
void fn_802B1920(int, int);
void fn_802B410C(void*, void*, int, int);
void fn_802C03B8(void);
}
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float t = X[r * 4 + 1] * Y[4 + c];
            t = X[r * 4] * Y[c] + t;
            C[r * 4 + c] = X[r * 4 + 2] * Y[8 + c] + t;
        }
        C[r * 4 + 3] = zero;
    }
    for (int c = 0; c < 3; c++) {
        float t = X[13] * Y[4 + c];
        t = X[12] * Y[c] + t;
        t = X[14] * Y[8 + c] + t;
        C[12 + c] = t + Y[12 + c];
    }
    C[15] = one;
}
extern "C" void fn_8029DED4(char* o)
{
    if (!F(int, o, 0x18) || !F(int, o, 0x8c) || (F(unsigned short, F(char*, o, 4), 2) & 1))
        return;
    lbl_803D6D48 = 1;
    lbl_804057E4 = F(char*, o, 4);
    char* lod;
    if (F(unsigned short, F(char*, o, 4), 2) & 4)
        lod = F(char*, F(char*, F(char*, o, 4), 0x78), 0);
    else
        lod = F(char*, F(char*, o, 4), 0x78);
    float zero = lbl_80383F4C[0];
    for (int k = 0; k < F(int, o, 0x18);) {
        char* P = F(char*, o, 4);
        Vec3f a = F(Vec3f, P, 0x50);
        Vec3f b = F(Vec3f, o + k * 12, 0x2c);
        Vec3f s(a.x + b.x, a.y + b.y, a.z + b.z);
        Vec3f tmp = s;
        int k4 = k * 4;
        k++;
        fn_8020C6D4(&tmp, P + 0x50, lbl_803D6148, lbl_803D5FB8);
        F32* dst = (F32*)(F(char*, o + 0x6c, k4) + 0xc);
        for (int i = 0; i < 16; i++)
            dst[i] = lbl_803D5FB8[i];
        float E[16];
        P = F(char*, o, 4);
        Mul4(E, (const F32*)(P + 0x10), lbl_803D5FB8, zero, lbl_80383F50[0]);
        fn_8000FBA0(lbl_803D6038, E);
        fn_802BA2C4(0);
        fn_802B973C(F(char*, o + 0x5c, k4) + 0xc);
        fn_802B8B64(0, F(int, o + 0x7c, k4), 1);
        unsigned short w;
        unsigned short h;
        fn_802B8BAC(0, F(int, o + 0x7c, k4), 0, &w, &h, 0);
        float rect[4];
        rect[0] = zero;
        rect[1] = zero;
        char* T = F(char*, lbl_803A9380, 0x50);
        rect[2] = (float)w / (float)F(unsigned short, T, 4);
        rect[3] = (float)h / (float)F(unsigned short, T, 6);
        fn_802B39F8(1, lbl_80405834, rect);
        fn_802BA0AC(1, 1, w - 2, h - 2);
        fn_802B1920(1, ((F(unsigned short, lbl_804057E4, 2) ^ 2) >> 1) & 1);
        fn_802B410C(lod, F(char*, o, 4) + 0x10, F(int, F(char*, o, 4), 4), F(int, F(char*, o, 4), 0xc));
        fn_802C03B8();
    }
    F(int, lbl_803D6D1C, 0x2c) = 0;
    F(int, lbl_803D6D1C, 0x30) = 1;
}
