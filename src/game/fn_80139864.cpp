#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" void SetYVel(char* p) { float f = ts_PopFloat(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); PORT_F(F32, PORT_F(GP(char), p, 0), 0x68) = f; }
