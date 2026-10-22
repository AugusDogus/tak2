#include "port/types.h"
#include "game/vtab.h"
// The byte at +0x10 as a float.
extern "C" float fn_8025E640(char* o)
{
    return (float)PORT_F(unsigned char, o, 0x10);
}
