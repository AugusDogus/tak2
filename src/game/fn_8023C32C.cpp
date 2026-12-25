#include "port/types.h"
// Initialises the state defaults.
extern "C" void fn_8023C32C(char* o)
{
    PORT_F(F32, o, 0xc8) = 1.0f;
    PORT_F(F32, o, 0xcc) = 1.0f;
    PORT_F(S32, o, 0xd0) = 1;
    PORT_F(F32, o, 0xe8) = 1.0f;
    PORT_F(F32, o, 0xec) = 1.0f;
    PORT_F(F32, o, 0xf0) = 1.0f;
    PORT_F(F32, o, 0xbc) = 1.0f;
    PORT_F(F32, o, 0xc0) = 1.0f;
    PORT_F(F32, o, 0xd4) = 0.05f;
    PORT_F(S32, o, 0x100) = 1;
    PORT_F(F32, o, 0x104) = 0.02f;
    PORT_F(S16, o, 0xb8) = -1;
    PORT_F(F32, o, 0xc4) = 1.0f;
}
