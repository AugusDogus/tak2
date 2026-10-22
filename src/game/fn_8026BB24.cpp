#include "port/types.h"
#include "game/vtab.h"
// Bit 1 of the flags at +0xc.
extern "C" int fn_8026BB24(char* o)
{
    return (PORT_F(S32, o, 0xc) >> 1) & 1;
}
