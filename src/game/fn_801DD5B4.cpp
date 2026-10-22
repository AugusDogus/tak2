#include "port/types.h"
extern "C" int fn_802AB650(void* o, int ch);
// Sets the owner's flag (+0x4f8) from the channel value (!= 0).
extern "C" void fn_801DD5B4(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    int v = fn_802AB650(o, ch) != 0;
    PORT_F(S32, g, 0x4f8) = v;
}
