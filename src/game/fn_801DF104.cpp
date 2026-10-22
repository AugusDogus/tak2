#include "port/types.h"
extern "C" void fn_802AB5A4(void* o, int ch, float v);
// Pushes the three floats at +0x40, +0x44 and +0x48 of the owner.
extern "C" void fn_801DF104(char* o, int ch)
{
    fn_802AB5A4(o, ch, PORT_F(F32, o, 0x40));
    fn_802AB5A4(o, ch, PORT_F(F32, o, 0x44));
    fn_802AB5A4(o, ch, PORT_F(F32, o, 0x48));
}
