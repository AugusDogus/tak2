#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int ts_PopInt(char*, int);
extern "C" void fn_80055000(char*, char*, int);
extern "C" void PersistentData__SetGlobal(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); int v = ts_PopInt(p, i); fn_80055000(gGame + 0x15c, h, v); if (own && h) delete[] h; }
