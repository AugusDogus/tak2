#include "port/types.h"
extern "C" int ts_PopInt(char*, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void CheckFlag(char* p, int i) { int a = ts_PopInt(p, i); int b = ts_PopInt(p, i); if ((b & a) == a) ts_PushInt(p, i, 1); else ts_PushInt(p, i, 0); }
