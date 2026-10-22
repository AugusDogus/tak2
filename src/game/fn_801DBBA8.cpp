#include "port/types.h"
extern "C" int fn_802AB650(void* o, int ch);
// Sets the owner's flag (+0x490) to (channel value == 1).
extern "C" void fn_801DBBA8(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    PORT_F(S32, PORT_F(char*, o, 0xc8), 0x490) = v == 1;
}
