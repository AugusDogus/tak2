#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB940(char* blk, int w, char* name, int v);

void fn_801BBA44(void* p);   // operator delete[]
}
// As fn_801DB320 on the entry of the channel.
extern "C" void fn_801DB3AC(char* o, int ch)
{
    int own;
    int w = fn_802AB650(o, ch);
    int v = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    char* e = fn_801D5FBC(o, ch, 0);
    fn_802AB940(PORT_F(char*, e, 0x80), w, name, v);
    if (own && name) fn_801BBA44(name);
}
