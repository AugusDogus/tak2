#include "port/types.h"
// Starts a ramp of the value at +0x8c of the object at +0x80 toward the target.
extern "C" void fn_80206BE4(char* o, float t, float b, int id)
{
    char* p = PORT_F(char*, o, 0x80);
    if (PORT_F(F32, p, 0x8c) == t) return;
    PORT_F(F32, o, 0x300) = t;
    PORT_F(F32, o, 0x304) = (t - PORT_F(F32, p, 0x8c)) / b;
    PORT_F(S32, o, 0x238) = id;
}
