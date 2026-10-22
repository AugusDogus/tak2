#include "port/types.h"
extern "C" {
extern char lbl_803D5328[];
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_8028BF70(char* tbl, char* name);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to the entry fn_8028BF70 finds in the global table for the name argument.
extern "C" void fn_801DFE5C(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    fn_802AB564(o, ch, fn_8028BF70(lbl_803D5328, name));
    if (own && name) fn_801BBA44(name);
}
