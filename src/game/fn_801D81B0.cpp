#include "port/types.h"
extern "C" {
extern F32 lbl_8037C920[];
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AF10C(int tbl, GP(char)* out, char* name);
int fn_802A0F40(char* n1, char* g, int b, float f1, float f2, float f3);
int fn_802A0E44(char* n1, char* hi, char* lo, float f1);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Creates an object from two names and two floats: with an item found for the second name its band (K - a*K .. a*K + K) is used, otherwise the owner's box.
extern "C" void fn_801D81B0(char* o, int ch)
{
    int own;
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    char* n1 = fn_802AB73C(o, ch, &own);
    char* n2 = fn_802AB73C(o, ch, &own);
    char* g = PORT_F(char*, o, 0xc8);
    char* item;
    int h;
    fn_802AF10C(PORT_F(S32, PORT_F(char*, g, 0x80), 0xc), &item, n2);
    if (item) {
        float t = a * lbl_8037C920[0];
        h = fn_802A0F40(n1, g, PORT_F(U8, item, 0xde), lbl_8037C920[0] - t, t + lbl_8037C920[0], b);
    } else {
        char* blk = PORT_F(char*, g, 0x80);
        h = fn_802A0E44(n1, blk + 0x6c, blk + 0x60, b);
    }
    fn_802AB564(o, ch, h);
    if (own) {
        if (n1) fn_801BBA44(n1);
        if (n2) fn_801BBA44(n2);
    }
}
