#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383F04[];
extern const F32 lbl_80383F08[];
extern const F32 lbl_80383F0C[];
void fn_8029C6AC(void*);
void fn_8029D2B0(void*, F32*, U32*);
int fn_802B85E0(void);
void fn_802BDD70(void*, int, int, int, int, int, int, int);
void fn_802C0C7C(void*);
void fn_802C0E3C(void*);
void fn_802B1920(int, int);
void fn_802BE39C(void*, F32*, F32*, F32*, int);
}
// out a2=4 a3=1
extern "C" void fn_8029C8A4(char* o)
{
    float col[4];
    unsigned flags;
    unsigned char b[4];
    float m[16];
    fn_8029C6AC(o);
    fn_8029D2B0(o, col, &flags);
    unsigned md = flags & 3;
    int k;
    if (md == 1)
        k = 8;
    else if (md == 2)
        k = 9;
    else
        k = 1;
    void* h = F(void*, o, 0x348);
    fn_802BDD70(h, 0, (short)fn_802B85E0(), 1, 0, 0, 0, k);
    b[0] = (int)(col[0] * lbl_80383F04[0]);
    b[1] = (int)(col[1] * lbl_80383F04[0]);
    b[2] = (int)(col[2] * lbl_80383F04[0]);
    b[3] = (int)(col[3] * lbl_80383F04[0]);
    unsigned c = *(U32*)b;
    fn_802C0C7C(F(void*, o, 0x344));
    F(unsigned, F(char*, F(GP(char)*, F(char*, o, 0x344), 0), 0x2c), F(int, F(char*, F(char*, o, 0x344), 0), 0x38)) = c;
    {
        char* P = F(char*, F(char*, o, 0x344), 0);
        F(unsigned, F(char*, P, 0x2c), F(int, P, 0x24) + F(int, P, 0x38)) = c;
    }
    {
        char* P = F(char*, F(char*, o, 0x344), 0);
        F(unsigned, F(char*, P, 0x2c), F(int, P, 0x24) * 2 + F(int, P, 0x38)) = c;
    }
    {
        char* P = F(char*, F(char*, o, 0x344), 0);
        F(unsigned, F(char*, P, 0x2c), F(int, P, 0x24) * 3 + F(int, P, 0x38)) = c;
    }
    fn_802C0E3C(F(void*, o, 0x344));
    float A = lbl_80383F0C[0];
    float B = lbl_80383F08[0];
    for (int i = 0; i < 16; i++)
        m[i] = (i % 5 == 0) ? B : A;
    fn_802B1920(0x17, 0);
    fn_802B1920(6, 0);
    fn_802B1920(5, 0);
    fn_802BE39C(F(void*, o, 0x348), m, m, m, 0);
    fn_802B1920(6, 1);
    fn_802B1920(0x17, 1);
    fn_802B1920(5, 1);
}
