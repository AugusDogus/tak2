#include "port/types.h"
// Copies the float at +0x398 of the owner's block to +0x28c.
extern "C" void fn_801D95FC(char* o)
{
    char* g = PORT_F(char*, o, 0xc8);
    PORT_F(F32, g, 0x28c) = PORT_F(F32, g, 0x398);
}
