#include "port/types.h"
extern "C" {
extern GP(char) lbl_8040594C;
extern F32 lbl_8037DCD0[], lbl_8037DCD4[], lbl_8037DCD8[], lbl_8037DCDC[], lbl_8037DCE0[], lbl_8037DCE4[];
int fn_802E82E0(void* g, int a, void* p, void* r, void* e, int b, int c, float f1, float f2, float f3, float f4, float f5, float f6, float f7);
void fn_802E8454(void* g, int h, float f);
}
// Creates the effect handle for the object (+0x3f4) and starts it.
extern "C" void fn_8020B538(char* o, float a, float b)
{
    int h = fn_802E82E0(lbl_8040594C, 0, o + 0x34, o + 0x40, PORT_F(char*, o, 0x80) + 0x8c, 0, 0, a, b, lbl_8037DCD0[0], lbl_8037DCD4[0], lbl_8037DCD8[0], lbl_8037DCDC[0], lbl_8037DCE0[0]);
    fn_802E8454(lbl_8040594C, h, lbl_8037DCE4[0]);
    PORT_F(S32, o, 0x3f4) = h;
}
