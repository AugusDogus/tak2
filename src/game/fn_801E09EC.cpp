#include "port/types.h"
extern "C" {
char* fn_802AB650(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the vector (z, y, x) the pointer stored in the object the channel points to refers to.
extern "C" void fn_801E09EC(char* o, int ch)
{
    char* q = PORT_F(char*, fn_802AB650(o, ch), 0);
    fn_802AB5A4(o, ch, PORT_F(F32, q, 8));
    fn_802AB5A4(o, ch, PORT_F(F32, q, 4));
    fn_802AB5A4(o, ch, PORT_F(F32, q, 0));
}
