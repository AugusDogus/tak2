#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" void OverrideZVel_80139A34(char* p, int b) { float f = ts_PopFloat(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), b); char* q = PORT_F(GP(char), p, 0x638); PORT_F(F32, q, 0x108) = f; PORT_F(S32, q, 0x104) = 1; }
