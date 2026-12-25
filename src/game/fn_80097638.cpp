#include "port/types.h"
extern "C" char* ts_PopInt(char*, int);
extern "C" void ts_PushFloat(char*, int, float);
extern "C" void Light__GetPointLightAttenuation(char* p, int b) { ts_PushFloat(p, b, PORT_F(F32, ts_PopInt(p, b), 0x58)); }
