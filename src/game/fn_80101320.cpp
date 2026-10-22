#include "port/types.h"
extern "C" void fn_80210F9C(char*, int, float, float);
extern "C" void fn_80101320(char* p, int v, float a, float b) { PORT_F(F32, p, 0x180) = b; fn_80210F9C(p, v, a, b); }
