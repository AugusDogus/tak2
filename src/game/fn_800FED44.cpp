#include "port/types.h"
extern "C" void fn_800FED44(char* p, float v) { if (PORT_F(F32, p, 0xf0) < v) PORT_F(F32, p, 0xf0) = v; }
