#include "port/types.h"
extern "C" void fn_800CA9FC(char* p, float a, float b, float c, float d) { PORT_F(F32, p, 0x8f4) = a; PORT_F(F32, p, 0x8f8) = b; PORT_F(F32, p, 0x8fc) = c; PORT_F(F32, p, 0x900) = d; }
