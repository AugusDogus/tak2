#include "port/types.h"
extern "C" int ts_PopInt(void* o, int ch);
// Sets the owner's flag (+0x4f4) to (channel value == 1).
extern "C" void Mover__SetIgnoreGroundCol(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    int v = ts_PopInt(o, ch);
    PORT_F(S32, g, 0x4f4) = v == 1;
}
