#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803839B0[];
float sinf(float x);
}
// Computes the value (+8) from the base (+0xc), optionally adding the sine term (flag 2), clamped to the limit.
extern "C" void Oscillator__Evaluate(char* o)
{
    PORT_F(F32, o, 8) = PORT_F(F32, o, 0xc);
    if (PORT_F(U16, o, 2) & 2) {
        float s = sinf(PORT_F(F32, o, 0x14));
        PORT_F(F32, o, 8) = PORT_F(F32, o, 0x1c) * s + PORT_F(F32, o, 8);
    }
    float k = lbl_803839B0[0];
    if (PORT_F(F32, o, 8) < k) PORT_F(F32, o, 8) = k;
}
