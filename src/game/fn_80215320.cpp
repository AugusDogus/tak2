#include "port/types.h"
// When enabled (+0xd4) records the three values (+0xc4, +0xcc as a running minimum..., +0xc8).
extern "C" void Camera__StartShake_80215320(char* o, float a, float b, float c)
{
    if (!PORT_F(S32, o, 0xd4)) return;
    float cur = PORT_F(F32, o, 0xcc);
    PORT_F(F32, o, 0xc4) = b;
    if (!(a < cur)) PORT_F(F32, o, 0xcc) = a;
    PORT_F(F32, o, 0xc8) = c;
}
