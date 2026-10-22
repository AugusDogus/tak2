#include "port/types.h"
struct O { char pad[0x14]; S32 i14; S32 i18; char pad1[0x10]; F32 f2c, f30; char pad2[8]; F32 f3c, f40; char pad3[0xc]; F32 f50, f54, f58, f5c; char pad4[0x24]; F32 tab[32]; };
extern "C" {
void fn_802D2DE0(void*, int, int, int, int, int);
void fn_802D3004(void*, float, float);
void fn_802D309C(void*, float, float);
void fn_802D3130(void*, float, float);
void fn_802D32EC(void*, float, float, float, float);
void fn_802D3728(void*, int, float, float, float, float);
void fn_802D9E60(void*);
}
extern "C" void fn_802CE0D4(O* o)
{
    char* q = (char*)o + 0x1a0;
    fn_802D2DE0(q, o->i14, o->i18, 0, 1, 1);
    int i = 0;
    float a = o->f2c;
    float b = o->f30;
    F32* p = (F32*)((char*)o + 0x84);
    fn_802D3004(q, a * o->f3c, b * o->f40);
    fn_802D309C(q, o->f3c, o->f40);
    fn_802D3130(q, o->f2c, o->f30);
    fn_802D32EC(q, o->f54, o->f58, o->f5c, o->f50);
    do {
        fn_802D3728((char*)o + 0x1a0, i, p[-3], p[-2], p[-1], p[0]);
        i++;
        p += 8;
    } while (i <= 3);
    char* s;
    int n = o->i18;
    if (n == 0x12345678) {
        s = (char*)o + 0x2f10;
        fn_802D2DE0(s, o->i14, 0x12345678, 0, 1, 1);
    } else {
        s = (char*)o + 0x2f10;
        fn_802D2DE0(s, o->i14, n - 9, 0, 1, 1);
    }
    fn_802D3130(s, o->f2c, o->f30);
    fn_802D9E60(s);
}
