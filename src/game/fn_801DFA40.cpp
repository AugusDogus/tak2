#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
int fn_80190C20(const char* a, const char* b);   // strcmp
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to 1 when the entry's name (+0x94 of its data block, +0x20) equals the name argument.
extern "C" void fn_801DFA40(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* e = fn_801D5FBC(o, ch, 0);
    int r = fn_80190C20(name, PORT_F(char*, PORT_F(char*, e, 0x80), 0x94) + 0x20) == 0;
    if (own && name) fn_801BBA44(name);
    fn_802AB564(o, ch, r);
}
