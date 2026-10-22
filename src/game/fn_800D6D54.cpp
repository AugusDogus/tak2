#include "port/types.h"
extern "C" void fn_800D6D54(char* p, float a, float b) { PORT_F(F32, p, 0xa34) = a * (PORT_F(F32, p, 0xa2c) / b); }
