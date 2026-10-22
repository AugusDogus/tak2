#include "port/types.h"
#include "game/vtab.h"
// Sets bit 0 of the byte at +0x4c.
extern "C" void fn_80279C30(char* o)
{
    PORT_F(unsigned char, o, 0x4c) = PORT_F(unsigned char, o, 0x4c) | 1;
}
