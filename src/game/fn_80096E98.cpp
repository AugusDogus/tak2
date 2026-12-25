#include "port/types.h"
extern "C" int ts_PopInt(char*, int);
extern "C" void SfxLoop_Stop(S32*);
extern "C" void Sound__Kill2DSfxLoop(char* p, int i) { S32 h = ts_PopInt(p, i); if (h) SfxLoop_Stop(&h); }
