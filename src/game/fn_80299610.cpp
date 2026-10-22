#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803A8E98[];
void fn_80299798(int a, S32* p, int c, int d, int e, float f1, float f2, float f3);
}
extern "C" void fn_80299610(int i, int d, int e)
{
    int off = i * 0x1c;
    char* b = lbl_803A8E98;
    char* b10 = b + 0x10;
    char* bm8 = b - 8;
    char* bm4 = b - 4;
    char* b8 = b + 8;
    char* bc = b + 0xc;
    int x = *(S32*)(b + off);
    float f3 = *(F32*)(b10 + off);
    int a = *(S32*)(bm8 + off);
    float f1 = *(F32*)(bm4 + off);
    int c = *(S32*)(b8 + off);
    float f2 = *(F32*)(bc + off);
    fn_80299798(a, &x, c, d, e, f1, f2, f3);
}
