#include "math/plain_calls.h"
#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" float cosf(float);
extern "C" float sinf(float);
extern "C" void SetZVel(char* p) { float f = ts_PopFloat(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); PORT_F(F32, PORT_F(GP(char), p, 0), 0x6c) = f * cosf(PORT_F(F32, PORT_F(GP(char), p, 0), 0x36c)); PORT_F(F32, PORT_F(GP(char), p, 0), 0x64) = f * sinf(PORT_F(F32, PORT_F(GP(char), p, 0), 0x36c)); }
