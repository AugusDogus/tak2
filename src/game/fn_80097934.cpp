#include "port/types.h"
extern "C" GP(char) gSound;
extern "C" int ts_PopInt(char*, int);
extern "C" int StreamQueue__SetPaused(char*, int);
extern "C" void PauseMusic(char* p, int i) { int f = ts_PopInt(p, i) != 0; StreamQueue__SetPaused(gSound, f); }
