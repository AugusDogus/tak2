#include "port/types.h"
extern "C" char* ts_PopInt(char*, int);
extern "C" void ts_PushFloat(char*, int, float);
extern "C" void CActor__GetVelocity(char* p, int i) { char* v = ts_PopInt(p, i); char* q = v + 0x64; ts_PushFloat(p, i, PORT_F(F32, q, 8)); ts_PushFloat(p, i, PORT_F(F32, q, 4)); ts_PushFloat(p, i, PORT_F(F32, v, 0x64)); }
