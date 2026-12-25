#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int ts_PopInt(char*, int);
extern "C" int fn_80055030(char*, char*, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void PersistentData__AddGlobal(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); int v = ts_PopInt(p, i); ts_PushInt(p, i, fn_80055030(gGame + 0x15c, h, v)); if (own && h) delete[] h; }
