#include "port/types.h"
extern "C" {
extern F32 lbl_8037C9BC[];
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_8026DCDC(int h, float f);
void fn_802AB564(void* o, int ch, int v);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the handle (+4) and the value (fn_8026DCDC of the sub-object's +0x1c; the default when there is no handle) of the entry's sub-object (+0x40c).
extern "C" void fn_801DC19C(char* o, int ch)
{
    char* s = fn_801D5FBC(o, ch, 0) + 0x40c;
    float f = lbl_8037C9BC[0];
    if (PORT_F(S32, s, 4)) f = fn_8026DCDC(PORT_F(S32, s, 4), PORT_F(F32, s, 0x1c));
    fn_802AB564(o, ch, PORT_F(S32, s, 4));
    fn_802AB5A4(o, ch, f);
}
