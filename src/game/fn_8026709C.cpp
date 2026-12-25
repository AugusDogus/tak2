#include "port/types.h"
#include "game/vtab.h"
extern "C" float sinf(float x);
// Sine of the argument scaled by the frequency at +0xc.
extern "C" float fn_8026709C(char* o, float f)
{
    return sinf(PORT_F(F32, o, 0xc) * f);
}
