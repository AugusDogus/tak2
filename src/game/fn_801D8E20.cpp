#include "port/types.h"
extern "C" {
extern F32 lbl_8037C944[];
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int Skeleton__FindBoneByName(int tbl, GP(char)* out, char* name);
int fn_80286054(char* n1, char* g, char* item, float f1, float f2);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Creates an object from two names and a float: the second name selects an item of the owner's table; the handle goes to the channel.
extern "C" void Protagonist__CreateAttacher(char* o, int ch)
{
    int own1;
    int own2;
    char* item;
    float f = ts_PopFloat(o, ch);
    char* n1 = ts_PopString(o, ch, &own1);
    char* n2 = ts_PopString(o, ch, &own2);
    char* g = PORT_F(char*, o, 0xc8);
    Skeleton__FindBoneByName(PORT_F(S32, PORT_F(char*, g, 0x80), 0xc), &item, n2);
    int h = fn_80286054(n1, g, item, lbl_8037C944[0], f);
    ts_PushInt(o, ch, h);
    if (own1 && n1) Heap_DeleteArray(n1);
    if (own2 && n2) Heap_DeleteArray(n2);
}
