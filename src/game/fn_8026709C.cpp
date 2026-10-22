#include "port/types.h"
#include "game/vtab.h"
extern "C" float fn_8018D424(float x);
// Sine of the argument scaled by the frequency at +0xc.
extern "C" float fn_8026709C(char* o, float f)
{
    return fn_8018D424(PORT_F(F32, o, 0xc) * f);
}
