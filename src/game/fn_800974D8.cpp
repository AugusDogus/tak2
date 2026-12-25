#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" char* ts_PopInt(char*, int);
extern "C" void Light__SetPointLightAttenuation(char* p, int i) { float f = ts_PopFloat(p, i); PORT_F(F32, ts_PopInt(p, i), 0x58) = f; }
