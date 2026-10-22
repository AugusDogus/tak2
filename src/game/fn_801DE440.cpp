#include "port/types.h"
extern "C" int fn_802AB650(void* o, int ch);
// Sets the owner's flag (+0x4f4) to (channel value == 1).
extern "C" void fn_801DE440(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    int v = fn_802AB650(o, ch);
    PORT_F(S32, g, 0x4f4) = v == 1;
}
