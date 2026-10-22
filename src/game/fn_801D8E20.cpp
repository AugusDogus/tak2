#include "port/types.h"
extern "C" {
extern F32 lbl_8037C944[];
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AF10C(int tbl, GP(char)* out, char* name);
int fn_80286054(char* n1, char* g, char* item, float f1, float f2);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Creates an object from two names and a float: the second name selects an item of the owner's table; the handle goes to the channel.
extern "C" void fn_801D8E20(char* o, int ch)
{
    int own1;
    int own2;
    char* item;
    float f = fn_802AB6B8(o, ch);
    char* n1 = fn_802AB73C(o, ch, &own1);
    char* n2 = fn_802AB73C(o, ch, &own2);
    char* g = PORT_F(char*, o, 0xc8);
    fn_802AF10C(PORT_F(S32, PORT_F(char*, g, 0x80), 0xc), &item, n2);
    int h = fn_80286054(n1, g, item, lbl_8037C944[0], f);
    fn_802AB564(o, ch, h);
    if (own1 && n1) fn_801BBA44(n1);
    if (own2 && n2) fn_801BBA44(n2);
}
