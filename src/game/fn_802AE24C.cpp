#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct M4 { F32 m[16]; };
extern "C" {
extern const F32 lbl_8038434C[];
extern const F32 lbl_80384350[];
extern char lbl_803D6B0C[];
void fn_8000FBA0(void*, M4*);
void fn_802AD530(void*);
}
extern "C" char* fn_802AE24C(char* o)
{
    if (F(unsigned, o, 0xdc) & 0x800000) {
        char* par = F(char*, o, 0xc0);
        if (par) {
            fn_802AE24C(par);
            F32* P = F(F32*, o, 0xc0);
            F32* L = (F32*)(o + 0x40);
            M4 c;
            for (int i = 0; i < 3; i++) {
                float a = L[i * 4], b = L[i * 4 + 1], d = L[i * 4 + 2];
                c.m[i * 4 + 0] = a * P[0] + b * P[4] + d * P[8];
                c.m[i * 4 + 1] = a * P[1] + b * P[5] + d * P[9];
                c.m[i * 4 + 2] = a * P[2] + b * P[6] + d * P[10];
                c.m[i * 4 + 3] = lbl_8038434C[0];
            }
            float a = L[12], b = L[13], d = L[14];
            c.m[12] = a * P[0] + b * P[4] + d * P[8] + P[12];
            c.m[13] = a * P[1] + b * P[5] + d * P[9] + P[13];
            c.m[14] = a * P[2] + b * P[6] + d * P[10] + P[14];
            c.m[15] = lbl_80384350[0];
            fn_8000FBA0(o, &c);
        } else {
            for (int i = 0; i < 16; i++)
                F(float, o, i * 4) = F(float, o, 0x40 + i * 4);
        }
        if (F(unsigned char, o, 0xdc) != 0x20)
            fn_802AD530(o);
        F(unsigned, o, 0xdc) = F(unsigned, o, 0xdc) & ~0x800000u;
        F(int, lbl_803D6B0C, 0x80) = F(int, lbl_803D6B0C, 0x80) + 1;
    }
    return o;
}
