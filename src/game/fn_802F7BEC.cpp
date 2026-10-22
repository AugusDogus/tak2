#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Col { unsigned char r, g, b, a; };
extern "C" {
extern const F32 lbl_8038A64C[];
extern const F32 lbl_8038A650[];
void fn_8029D518(float, float, float, float);
void fn_802B3F14(float);
void fn_802B3F20(float);
void fn_802B3F84(Col*);  // in a1=1
void fn_802B3F50(int);
void fn_802B3F38(float);
void fn_802B3F44(float);
void fn_802B3F5C(Col*);  // in a1=1
void fn_802B3F6C(int);
void fn_802B3F78(float);
void fn_8028AB9C(void*);
void fn_802F8064(void*, void*, void*);
void fn_8028B01C(int);
int fn_8028AD28(void*);
}
extern "C" void fn_802F7BEC(char* o, int doList)
{
    if (!(F(float, o, 0x1c) >= F(float, o, 0x18)))
        F(float, o, 0x1c) = F(float, o, 0x18);
    float a = F(float, o, 0x10);
    float lo = a;
    float n = a * F(float, o, 0x1c);
    float f = a * F(float, o, 0x18);
    if (!(n > lo))
        lo = n + lbl_8038A64C[0];
    float k = lbl_8038A650[0];
    fn_8029D518(F(float, o, 0x2c) * k, F(float, o, 0x30) * k, F(float, o, 0x34) * k, F(float, o, 0x38) * k);
    fn_802B3F14(F(float, o, 0xc));
    fn_802B3F20(lo);
    Col c;
    *(S32*)&c = 0;
    c.r = (int)F(float, o, 0x0);
    c.g = (int)F(float, o, 0x4);
    c.b = (int)F(float, o, 0x8);
    Col c1 = c;
    fn_802B3F84(&c1);
    fn_802B3F50(1);
    fn_802B3F38(f);
    fn_802B3F44(n);
    Col d;
    *(S32*)&d = 0;
    d.r = (int)F(float, o, 0x20);
    d.g = (int)F(float, o, 0x24);
    d.b = (int)F(float, o, 0x28);
    Col d1 = d;
    fn_802B3F5C(&d1);
    fn_802B3F6C(0);
    fn_802B3F78(F(float, o, 0x14));
    if (doList) {
        int j = 0;
        fn_8028AB9C(o + 0x3c);
        char* p = o + 0x48;
        char* flag = o + 0x4c;
        char* q = o + 0x110;
        int off = 0;
        for (int i = 5; i != 0; i--) {
            if (j <= 4 && *(S32*)flag == 1) {
                fn_802F8064(o, p, q);
                S32* slots = (S32*)(o + 0x214);
                if (*(S32*)((char*)slots + off))
                    fn_8028B01C(*(S32*)((char*)slots + off));
                j++;
                *(S32*)((char*)slots + off) = fn_8028AD28(q);
                q += 0x34;
                off += 4;
            }
            p += 0x28;
            flag += 0x28;
        }
    }
}
