#include "port/types.h"
extern "C" {
char* fn_802AB650(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the vector (z, y, x) the channel points to.
extern "C" void fn_801E0988(char* o, int ch)
{
    char* p = fn_802AB650(o, ch);
    fn_802AB5A4(o, ch, PORT_F(F32, p, 8));
    fn_802AB5A4(o, ch, PORT_F(F32, p, 4));
    fn_802AB5A4(o, ch, PORT_F(F32, p, 0));
}
