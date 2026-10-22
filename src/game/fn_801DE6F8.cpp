#include "port/types.h"
extern "C" {
char* fn_802AB650(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the vector (z, y, x) at +0x50 of the object in the channel.
extern "C" void fn_801DE6F8(char* o, int ch)
{
    char* e = fn_802AB650(o, ch);
    F32* p = (F32*)(e + 0x50);
    fn_802AB5A4(o, ch, p[2]);
    fn_802AB5A4(o, ch, p[1]);
    fn_802AB5A4(o, ch, PORT_F(F32, e, 0x50));
}
