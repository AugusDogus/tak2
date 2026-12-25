#include "port/types.h"
extern "C" {
extern F32 lbl_8037C920[];
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int Skeleton__FindBoneByName(int tbl, GP(char)* out, char* name);
int fn_802A0F40(char* n1, char* g, int b, float f1, float f2, float f3);
int fn_802A0E44(char* n1, char* hi, char* lo, float f1);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Creates an object from two names and two floats: with an item found for the second name its band (K - a*K .. a*K + K) is used, otherwise the owner's box.
extern "C" void Actor__CreateSwooshFromRecord(char* o, int ch)
{
    int own;
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    char* n1 = ts_PopString(o, ch, &own);
    char* n2 = ts_PopString(o, ch, &own);
    char* g = PORT_F(char*, o, 0xc8);
    char* item;
    int h;
    Skeleton__FindBoneByName(PORT_F(S32, PORT_F(char*, g, 0x80), 0xc), &item, n2);
    if (item) {
        float t = a * lbl_8037C920[0];
        h = fn_802A0F40(n1, g, PORT_F(U8, item, 0xde), lbl_8037C920[0] - t, t + lbl_8037C920[0], b);
    } else {
        char* blk = PORT_F(char*, g, 0x80);
        h = fn_802A0E44(n1, blk + 0x6c, blk + 0x60, b);
    }
    ts_PushInt(o, ch, h);
    if (own) {
        if (n1) Heap_DeleteArray(n1);
        if (n2) Heap_DeleteArray(n2);
    }
}
