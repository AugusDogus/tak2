#include "port/types.h"
extern "C" int ts_PopInt(void* o, int ch);
// Sets the owner's flag (+0x490) to (channel value == 1).
extern "C" void Floater__PathReverseAtEnd(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    PORT_F(S32, PORT_F(char*, o, 0xc8), 0x490) = v == 1;
}
