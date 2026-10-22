#include "port/types.h"
// Returns the byte at +0xc8 of the record reached through +0xc, +0x34 and +0xd8.
extern "C" unsigned char fn_8023A764(char* o)
{
    return PORT_F(unsigned char, PORT_F(char*, PORT_F(char*, PORT_F(char*, o, 0xc), 0x34), 0xd8), 0xc8);
}
