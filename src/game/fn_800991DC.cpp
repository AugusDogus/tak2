#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int PersistentData__TallyDataByNameImpl(char*, char*);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void PersistentData__TallyDataByName(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); ts_PushInt(p, i, PersistentData__TallyDataByNameImpl(gGame + 0x15c, h)); if (own && h) delete[] h; }
