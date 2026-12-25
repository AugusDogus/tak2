#include "port/types.h"
#include "game/vtab.h"
extern "C" float Voice__ComputeVolume(void* o);
// Product of the base value and the two factors (+0x9c, +0xa8).
extern "C" float fn_80267BC4(char* o)
{
    return Voice__ComputeVolume(o) * PORT_F(F32, o, 0x9c) * PORT_F(F32, o, 0xa8);
}
