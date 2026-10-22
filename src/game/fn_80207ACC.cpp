#include "port/types.h"
extern "C" {
extern S32 lbl_80405700;
extern char lbl_803D5340[];
void fn_801CA81C(void* t, int id, int a, int b, void* o);
}
// Sets the owner id once (+0x36c) and notifies.
extern "C" void fn_80207ACC(char* o, int a)
{
    if (!PORT_F(S32, o, 0x36c)) {
        int g = lbl_80405700;
        PORT_F(S32, o, 0x36c) = a;
        if (g) fn_801CA81C(lbl_803D5340, g, 0, a, o);
    }
}
