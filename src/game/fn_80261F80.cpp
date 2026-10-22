#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_80405790[1];
extern const F32 lbl_80381BD8[];
extern const F64 lbl_80381BE0[];
extern S32 lbl_804070D0;
extern S32 lbl_804070DC;
extern S32 lbl_804070E8;
extern U16 lbl_803A89F4[];
void fn_80262420(void);
int fn_80310480(int, void (*)(void), void*);
float fn_80262494(void);
int fn_8026B3FC(float f);   // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
void fn_80313C00(int, int, int, int, int, int, int, int);
void fn_80312C44(int, void*);
void fn_80312AD8(int, int);
void fn_80312DF8(int, void*);
void fn_80312D54(int, void*);
void fn_80312F28(int, void*);
void fn_80312B9C(int, int);
}
extern "C" void* fn_80261F80(char* o, char* b)
{
    char* n = F(char*, o, 0x4fc);
    if (!n)
        return 0;
    int h = fn_80310480(1, fn_80262420, n);
    if (!h)
        return 0;
    if (F(char*, o, 0x4fc) == n)
        F(char*, o, 0x4fc) = F(char*, n, 0);
    else
        F(char*, F(char*, n, 4), 0) = F(char*, n, 0);
    if (F(char*, o, 0x500) == n)
        F(char*, o, 0x500) = F(char*, n, 4);
    else
        F(char*, F(char*, n, 0), 4) = F(char*, n, 4);
    F(int, n, 0) = 0;
    F(int, n, 4) = 0;
    F(int, o, 0x508)--;
    F(int, n, 8) = h;
    float fv = (float)F(unsigned, b, 8) / lbl_80405790[0] * lbl_80381BD8[0];
    unsigned u;
    if (!(fv >= lbl_80381BE0[0]))
        u = (int)fv;
    else
        u = (int)(fv - lbl_80381BE0[0]) ^ 0x80000000;
    lbl_803A89F4[1] = u;
    lbl_803A89F4[0] = u >> 16;
    float f = fn_80262494();
    int r = fn_8026B3FC(f);
    int q = lbl_804070D0;
    int m = q * r / -10000;
    fn_80313C00(h, 1, m, q, q, lbl_804070DC, lbl_804070E8, 0);
    fn_80312C44(h, b + 0x10);
    fn_80312AD8(h, 1);
    fn_80312DF8(h, lbl_803A89F4);
    fn_80312D54(h, b + 0x20);
    fn_80312F28(h, b + 0x48);
    fn_80312B9C(h, 0);
    char* hd = F(char*, o, 0x4ec);
    if (!hd) {
        F(char*, o, 0x4f0) = n;
        F(char*, o, 0x4ec) = n;
        F(char*, n, 4) = hd;
        F(char*, n, 0) = hd;
    } else {
        F(char*, n, 0) = hd;
        F(int, n, 4) = 0;
        F(char*, F(char*, o, 0x4ec), 4) = n;
        F(char*, o, 0x4ec) = n;
    }
    F(int, o, 0x4f8)++;
    return n;
}
