#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" char* ts_PopInt(char*, int);
extern "C" void CActor__SetVelocity(char* p, int i) { float z = ts_PopFloat(p, i); float y = ts_PopFloat(p, i); float x = ts_PopFloat(p, i); char* d = ts_PopInt(p, i) + 0x64; PORT_F(F32, d, 0) = x; PORT_F(F32, d, 4) = y; PORT_F(F32, d, 8) = z; }
