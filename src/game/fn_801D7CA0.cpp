#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AF10C(int tbl, S32* out, char* name);
void fn_802AD470(int h, float v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Looks the name argument up in the entry's table (+0x80 block, +0xc) and sets the found item to the float argument.
extern "C" void fn_801D7CA0(char* o, int ch)
{
    int own;
    int item;
    float v = fn_802AB6B8(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    char* e = fn_801D5FBC(o, ch, 0);
    fn_802AF10C(PORT_F(S32, PORT_F(char*, e, 0x80), 0xc), &item, name);
    fn_802AD470(item, v);
    if (own && name) fn_801BBA44(name);
}
