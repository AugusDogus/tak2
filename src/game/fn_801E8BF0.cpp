#include "port/types.h"
extern "C" {
float sinf(float x);
float cosf(float x);
}
// Sets the x and z of the vector at +0x64 from the angle at +0x2a4, negated, scaled by the argument.
extern "C" void fn_801E8BF0(char* o, float f)
{
    char* p = o + 0x2a0;
    char* q = o + 0x64;
    PORT_F(F32, o, 0x64) = -sinf(PORT_F(F32, p, 4)) * f;
    PORT_F(F32, q, 8) = -cosf(PORT_F(F32, p, 4)) * f;
}
