#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803A8E98[];
void fn_80299760(int a, S32* p, S32* q, int c, int d, int e, float f1, float f2, float f3);
}
extern "C" void fn_80299590(int i, int d, int e)
{
    int off = i * 0x1c;
    char* b = lbl_803A8E98;
    char* b4 = b + 4;
    char* bm8 = b - 8;
    char* b10 = b + 0x10;
    char* b8 = b + 8;
    char* bm4 = b - 4;
    char* bc = b + 0xc;
    int y = *(S32*)(b4 + off);
    int x = *(S32*)(b + off);
    int a = *(S32*)(bm8 + off);
    float f3 = *(F32*)(b10 + off);
    int c = *(S32*)(b8 + off);
    float f1 = *(F32*)(bm4 + off);
    float f2 = *(F32*)(bc + off);
    fn_80299760(a, &x, &y, c, d, e, f1, f2, f3);
}
