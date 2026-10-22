#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Gl { char pad[0x80]; S32 cnt; };
extern "C" {
extern Gl lbl_803D6B0C;
extern const F32 lbl_8038432C[];
extern const F32 lbl_80384330[];
void fn_802ADD1C(void*);
void fn_802AD530(void*);
void fn_8000FBA0(void*, F32*);
void fn_802ADAF8(void*);
}
extern "C" void fn_802ADAF8(void* o)
{
    if (F(unsigned char, F(char*, o, 0xd8), 0xce))
        fn_802ADD1C(o);
    if (F(unsigned, o, 0xdc) & 0x800000) {
        F32* P = F(F32*, o, 0xc0);
        F32* L = (F32*)((char*)o + 0x40);
        float R[16];
        float k = lbl_8038432C[0];
        for (int i = 0; i < 3; i++) {
            F32* l = L + i * 4;
            F32* r = R + i * 4;
            r[0] = l[0] * P[0] + l[1] * P[4] + l[2] * P[8];
            r[1] = l[0] * P[1] + l[1] * P[5] + l[2] * P[9];
            r[2] = l[0] * P[2] + l[1] * P[6] + l[2] * P[10];
            r[3] = k;
        }
        F32* l = L + 12;
        R[12] = l[0] * P[0] + l[1] * P[4] + l[2] * P[8] + P[12];
        R[13] = l[0] * P[1] + l[1] * P[5] + l[2] * P[9] + P[13];
        R[14] = l[0] * P[2] + l[1] * P[6] + l[2] * P[10] + P[14];
        R[15] = lbl_80384330[0];
        fn_8000FBA0(o, R);
        if (F(unsigned char, o, 0xdc) != 0x20)
            fn_802AD530(o);
        F(unsigned, o, 0xdc) = F(unsigned, o, 0xdc) & 0xff7fffff;
        lbl_803D6B0C.cnt = lbl_803D6B0C.cnt + 1;
    }
    if (F(void*, o, 0xc8))
        fn_802ADAF8(F(void*, o, 0xc8));
    if (F(void*, o, 0xcc))
        fn_802ADAF8(F(void*, o, 0xcc));
}
