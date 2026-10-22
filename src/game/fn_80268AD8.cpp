#include "port/types.h"
#include "game/vtab.h"
extern "C" float fn_8026484C(void* p);
// Sum of the base value and the two terms (+0x30, +0x40).
extern "C" float fn_80268AD8(char* o)
{
    return fn_8026484C(PORT_F(char*, o, 0)) + PORT_F(F32, o, 0x30) + PORT_F(F32, o, 0x40);
}
