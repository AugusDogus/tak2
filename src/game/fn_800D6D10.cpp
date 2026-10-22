#include "port/types.h"
extern "C" void fn_800D6D10(char* p, float lim, float a, float b) { float v = PORT_F(F32, p, 0xa2c) + a * b; PORT_F(F32, p, 0xa2c) = v; if (v > lim) PORT_F(F32, p, 0xa2c) = lim; }
