#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_801E9488(char* g, float a, float b);
}
// Passes two channel floats (second first) to fn_801E9488 with the owner's block.
extern "C" void fn_801DE36C(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    fn_801E9488(PORT_F(char*, o, 0xc8), b, a);
}
