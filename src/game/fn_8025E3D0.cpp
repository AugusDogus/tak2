#include "port/types.h"
#include "game/vtab.h"
// Returns bit 0 of the flags of the object at +4.
extern "C" int fn_8025E3D0(char* o)
{
    return PORT_F(S32, PORT_F(char*, o, 4), 8) & 1;
}
