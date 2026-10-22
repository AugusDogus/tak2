#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80380890[];
extern const F32 lbl_80380894[];
extern const F32 lbl_80380898[];
F32* fn_802AE24C(void*);
void fn_8000FBA0(F32*, F32*);
void fn_801BDE90(void*, void*, F32*, int);  // in a3=16
void fn_801BDA74(void*, void*, int);
void fn_801BDB48(void*, int, float);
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
extern "C" void fn_80241E34(char* o, int j, int flag)
{
    float zero = lbl_80380890[0];
    float one = lbl_80380894[0];
    for (int i = 1; i < F(int, o, 8);) {
        int seg = i * 0x34;
        char* node = F(char*, F(char*, o, 0xc), seg);
        int next = i + 1;
        char* B = F(char*, node, 0xd8);
        int jm = j % 7;
        F32* m = fn_802AE24C(node);
        float E[16];
        float Fm[16];
        float H[16];
        float K[16];
        Mul4(E, (const F32*)B, m, zero, one);
        for (int k = 0; k < 16; k++)
            Fm[k] = E[k];
        const F32* G = F(const F32*, o, 0x10);
        Mul4(H, Fm, G, zero, one);
        fn_8000FBA0(K, H);
        float L[16];
        for (int k = 0; k < 16; k++)
            L[k] = K[k];
        F32* tr = (F32*)(F(char*, o, 0xc) + seg - 0xc);
        L[12] = tr[0];
        L[13] = tr[1];
        L[14] = tr[2];
        fn_801BDE90(B + 0xd0, B + 0xdc, L, jm);
        if (flag) {
            char* P = F(char*, o, 0xc);
            fn_801BDA74(P + (seg - 0x34) + 0x28, P + seg + 0x28, jm);
            fn_801BDB48(P + (seg - 0x34) + 0x28, jm, lbl_80380898[0]);
            fn_801BDB48(P + seg + 0x28, jm, lbl_80380898[0]);
        }
        i = next;
        j++;
    }
}
