#include "port/types.h"
extern "C" {
extern F32 lbl_8037C97C[];
float fn_802AB6B8(void* o, int ch);
void fn_80205D20(char* g, float x, float y, float z, float w);
}
// Reads three channel floats and passes them with a constant and the owner's block to fn_80205D20.
extern "C" void fn_801D9EC0(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    fn_80205D20(PORT_F(char*, o, 0xc8), c, b, a, lbl_8037C97C[0]);
}
