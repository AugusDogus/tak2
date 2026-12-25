#include "port/types.h"
extern "C" char gDataPath[];
extern "C" int ts_PopInt(char*, int);
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int LoadModelDBL(char*, char*, int, int);
extern "C" int dblLoad(char*, int, int);
extern "C" void PreloadFile(char* p, int i) { int f = 1; if (!ts_PopInt(p, i)) f = 0; S32 own; char* h = ts_PopString(p, i, &own); if (f) LoadModelDBL(gDataPath, h, 0, 0); else dblLoad(h, 0, 0); if (own && h) delete[] h; }
