#include "port/types.h"
extern "C" void fn_80187FB8(char* p, float a, float b, float c) { PORT_F(F32, p, 0) = a; PORT_F(F32, p, 4) = b; if (!(c < a)) PORT_F(F32, p, 8) = c; else PORT_F(F32, p, 8) = a; }
