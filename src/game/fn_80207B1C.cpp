#include "port/types.h"
extern "C" {
extern S32 lbl_80405704;
extern char lbl_803D5340[];
void fn_801CA81C(void* t, int id, int a, int b, void* o);
}
// Clears the owner id (+0x36c) and notifies.
extern "C" void fn_80207B1C(char* o, int a)
{
    int g = lbl_80405704;
    PORT_F(S32, o, 0x36c) = 0;
    if (g) fn_801CA81C(lbl_803D5340, g, 0, a, o);
}
