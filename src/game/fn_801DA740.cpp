#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_8020B538(char* g, float a, float b);
}
// Passes two channel floats to fn_8020B538 with the owner's block.
extern "C" void fn_801DA740(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    fn_8020B538(PORT_F(char*, o, 0xc8), a, b);
}
