#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8023B958(char* g, char* name, unsigned char* out);
void fn_8023BD50(char* g, int a, int b);
void fn_801BBA44(void* p);   // operator delete[]
}
// As fn_801D7D3C on the entry of the channel (fn_801D5FBC) instead of the owner's block.
extern "C" void fn_801D7DCC(char* o, int ch)
{
    int own;
    unsigned char b;
    int a = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    char* g = fn_801D5FBC(o, ch, 0);
    fn_8023B958(g, name, &b);
    fn_8023BD50(g, b, a == 1);
    if (own && name) fn_801BBA44(name);
}
