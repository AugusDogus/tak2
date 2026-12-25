#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" void fn_800055EC(char* p, float a, float b) { F(F32, p, 0x30) = b; if (a != -1000.0f) F(F32, p, 0x38) = a; }
