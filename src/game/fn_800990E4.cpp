#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int CPersistentData_GetInt(char*, char*);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void PersistentData__GetGlobal(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); ts_PushInt(p, i, CPersistentData_GetInt(gGame + 0x15c, h)); if (own && h) delete[] h; }
