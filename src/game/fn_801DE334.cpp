#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_801E8C54(char* g, float f);
}
// Passes the channel float to fn_801E8C54 with the owner's block.
extern "C" void fn_801DE334(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    fn_801E8C54(g, fn_802AB6B8(o, ch));
}
