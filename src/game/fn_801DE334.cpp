#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void fn_801E8C54(char* g, float f);
}
// Passes the channel float to fn_801E8C54 with the owner's block.
extern "C" void Mover__PlaceOnGround(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    fn_801E8C54(g, ts_PopFloat(o, ch));
}
