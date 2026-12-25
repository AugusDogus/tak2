#include "port/types.h"
extern "C" {
extern S32 lbl_803DC248[];
void fn_802D24E4(void*, int, int, int, int, int);
void CMenuItem_SetSize(void*, float, float);
void fn_802D3130(void*, float, float);
void CMenuItem_SetPos(void*, float, float);
void fn_802D31F4(void*, int);
void fn_802D3818(void*, int, float, float);
void Sphere__SetCornerColor(void*, int, float, float, float, float);
void fn_802D259C(void*);
}
extern "C" void fn_802CF558(char* o, int a)
{
    char* p = o + 0x10000;
    *(S32*)(p - 0x554c) = a;
    if (a) {
        char* q = p - 0x58d8;
        fn_802D24E4(q, lbl_803DC248[0], 0x12345678, 0, 1, 1);
        CMenuItem_SetSize(q, 0.5f, 0.5f);
        fn_802D3130(q, 16.0f, 16.0f);
        CMenuItem_SetPos(q, 0.0f, 0.0f);
        fn_802D31F4(q, -0x8c);
        fn_802D3818(q, 1, 0.0f, *(F32*)(p - 0x58a8) * 0.5f);
        fn_802D3818(q, 2, 0.0f, *(F32*)(p - 0x58a8) * -0.5f);
        Sphere__SetCornerColor(q, 0, 0.306f, 0.486f, 0.627f, 0.8f);
        Sphere__SetCornerColor(q, 1, 0.306f, 0.486f, 0.627f, 0.8f);
        Sphere__SetCornerColor(q, 2, 0.129f, 0.231f, 0.424f, 0.8f);
        Sphere__SetCornerColor(q, 3, 0.129f, 0.231f, 0.424f, 0.8f);
    } else {
        fn_802D259C(p - 0x58d8);
    }
}
