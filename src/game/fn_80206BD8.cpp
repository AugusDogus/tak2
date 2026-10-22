#include "port/types.h"
// Returns the value at +0x8c of the object at +0x80.
extern "C" float fn_80206BD8(char* o)
{
    return PORT_F(F32, PORT_F(char*, o, 0x80), 0x8c);
}
