#include "port/types.h"
#include "game/vtab.h"
// True when the counter at +0x1c is positive.
extern "C" int fn_80268A04(char* o)
{
    return PORT_F(S32, o, 0x1c) > 0;
}
