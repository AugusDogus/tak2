#include "port/types.h"
extern "C" int ts_PopInt(void* o, int ch);
// Sets the owner's flag (+0x4f8) from the channel value (!= 0).
extern "C" void Mover__SetKeepAwayFromWall(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    int v = ts_PopInt(o, ch) != 0;
    PORT_F(S32, g, 0x4f8) = v;
}
