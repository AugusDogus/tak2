#include "port/types.h"
// Stores the value at +0x8c of the object at +0x80.
extern "C" void fn_80206BCC(char* o, float f)
{
    PORT_F(F32, PORT_F(char*, o, 0x80), 0x8c) = f;
}
