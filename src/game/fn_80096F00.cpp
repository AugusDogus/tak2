#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" char* ts_PopInt(char*, int);
extern "C" int fn_801C0DB0(char*, float);
extern "C" void Sound__ChangePitch(char* p, int i) { float f = ts_PopFloat(p, i); char* h = ts_PopInt(p, i); if (h) fn_801C0DB0(h, f); }
