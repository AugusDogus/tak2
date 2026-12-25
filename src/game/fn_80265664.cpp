#include "port/types.h"
#include "game/vtab.h"
// True when either of the two counters (+0x28, +0x2c) is non-zero.
extern "C" int AmbientTrack__HasRepeatDelay(char* o)
{
    int r = 0;
    if (PORT_F(S32, o, 0x28) || PORT_F(S32, o, 0x2c)) r = 1;
    return r;
}
