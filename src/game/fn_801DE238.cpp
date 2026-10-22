#include "port/types.h"
extern "C" {
extern F32 lbl_8037C9E8[];
float fn_802AB6B8(void* o, int ch);
float fn_801B6C00(float a, float b, float c);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes fn_801B6C00(default, channel float, owner's value +0x534).
extern "C" void fn_801DE238(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    fn_802AB5A4(o, ch, fn_801B6C00(lbl_8037C9E8[0], f, PORT_F(F32, g, 0x534)));
}
