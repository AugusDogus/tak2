#include "port/types.h"
extern "C" float fn_802AB6B8(void* o, int ch);
// Sets the owner's float (+0x43c) from the channel.
extern "C" void fn_801DC57C(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    PORT_F(F32, g, 0x43c) = fn_802AB6B8(o, ch);
}
