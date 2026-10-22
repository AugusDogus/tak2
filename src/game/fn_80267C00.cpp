#include "port/types.h"
#include "game/vtab.h"
extern "C" float fn_80268AD8(void* o);
// Base value plus the product of the two terms (+0xa4, +0xac).
extern "C" float fn_80267C00(char* o)
{
    return PORT_F(F32, o, 0xa4) * PORT_F(F32, o, 0xac) + fn_80268AD8(o);
}
