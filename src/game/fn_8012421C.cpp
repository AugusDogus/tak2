#include "port/types.h"
extern "C" void fn_8014ED4C(char*, float);
extern "C" void fn_8012421C(char* p, float d) { if ((unsigned)(PORT_F(S32, p, 0x1a4) - 2) <= 1) PORT_F(F32, p, 0x1ac) = PORT_F(F32, p, 0x1b0) - d; fn_8014ED4C(PORT_F(GP(char), p, 0xf0), d); }
