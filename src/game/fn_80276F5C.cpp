#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383264[], lbl_80383268[], lbl_8038326C[];
int fn_80275B34(void*, int);
char* fn_80276090(void*, int);
int fn_802B7EE4(void);
int fn_802B86B0(int, unsigned, int, int);
int fn_802735E8(void*, int, int, int, int, int, int, int);
void fn_802984A0(void*, unsigned);
void fn_8020F088(void*, F32*, F32*, F32*, F32*, F32*, F32*, F32*, F32*);  // out a2=6 a3=3 a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
char* fn_802776E0(void*);
}
extern "C" void fn_80276F5C(char* o, void* a, void* b, void* c)
{
    void* sel;
    if (F(unsigned short, o, 2) & 4)
        sel = c;
    else
        sel = b;
    F(int, o, 0x78) = fn_80275B34(sel, F(int, o, 0x78));
    F(char*, o, 0x94) = o + F(int, o, 0x94);
    char* P = F(char*, o, 0x94);
    if (F(int, P, 0x14) == -1)
        F(int, P, 0x14) = 0;
    else
        F(int, F(char*, o, 0x94), 0x14) = fn_80275B34(a, F(int, P, 0x14));
    for (int k = 0; k < 2; k++) {
        unsigned v = F(unsigned, o + 4, k * 4);
        if (v != 0xffffffffu) {
            char* r = fn_80276090(o, k);
            if (v < F(unsigned, r, 0x98))
                F(int, o + 4, k * 4) = F(S32*, r, 0x9c)[v];
            else
                F(int, o + 4, k * 4) = 0;
        } else
            F(int, o + 4, k * 4) = 0;
    }
    if (F(short, o, 0x90) == -1 || !fn_802B7EE4())
        F(int, o, 0x90) = 0;
    else
        F(int, o, 0x90) = fn_802B86B0(fn_802B7EE4(), F(unsigned short, o, 0x90), 0, F(short, o, 0x92));
    F(int, F(char*, o, 0x94), 0) = 0;
    F(int, F(char*, o, 0x94), 0x10) = 0;
    F(int, F(char*, o, 0x94), 0x18) = 0;
    for (int k = 0; k < 2; k++)
        F(int, F(char*, o, 0x94) + 4, k * 4) = 0;
    char* r0 = fn_80276090(o, 0);
    int res = fn_802735E8(r0, 0, 0, 0, 0, 0, 0, 0);
    if (res)
        fn_802984A0(o, (unsigned short)res);
    if (F(unsigned, o, 0) & 0x8010) {
        float sb[0x20];
        char* m = o + 0x10;
        F32* b10 = sb;
        F32* b38 = sb + 10;
        F32* b78 = sb + 0x20 - 8;
        float c7c;
        float c80;
        float c84;
        float c88;
        float c8c;
        float b78v;
        fn_8020F088(m, b10, b38, &b78v, &c7c, &c80, &c84, &c88, &c8c);
        float v3x = b10[3], v3y = b10[4], v3z = b10[5];
        float Wx = b78v, Wy = c7c, Wz = c80;
        if (!(v3y < lbl_80383264[0])) {
            float z = lbl_80383268[0];
            F(float, o, 0x10) = Wx;
            F(float, o, 0x24) = Wy;
            F(float, o, 0x48) = z;
            F(float, o, 0x40) = z;
            F(float, o, 0x44) = z;
            F(float, o, 0x38) = Wz;
            F(float, o, 0x14) = z; F(float, o, 0x18) = z; F(float, o, 0x1c) = z; F(float, o, 0x20) = z;
            F(float, o, 0x28) = z; F(float, o, 0x2c) = z; F(float, o, 0x30) = z; F(float, o, 0x34) = z;
            F(float, o, 0x3c) = z;
            F(float, o, 0x4c) = lbl_8038326C[0];
            F(float, o, 0x48) = b38[2];
            F(float, o, 0x40) = b38[0];
            F(float, o, 0x44) = b38[1];
        }
    }
    if (F(unsigned short, o, 0x9a) & 1)
        F(char*, o, 0xa0) = fn_802776E0(operator new(0x54));
}
