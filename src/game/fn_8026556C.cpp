#include "port/types.h"
#include "game/vtab.h"
// True when the name (first byte) is empty.
extern "C" int fn_8026556C(char* o)
{
    return PORT_F(char, o, 0) == 0;
}
