#include "port/types.h"
#include "game/vtab.h"
// True when the first word is zero.
extern "C" int fn_80259998(char* o)
{
    return PORT_F(S32, o, 0) == 0;
}
