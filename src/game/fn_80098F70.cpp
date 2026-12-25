#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int ts_PopInt(char*, int);
extern "C" int CGameMgr_FindLevel(char*, char*);
extern "C" void PersistentData__SetValue(char*, char*, char*, int, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void PersistentData__SetLevel(char* p, int i) { S32 o1, o2, o3; char* a = ts_PopString(p, i, &o1); char* b = ts_PopString(p, i, &o2); char* c = ts_PopString(p, i, &o3); int k = ts_PopInt(p, i); char* g = gGame; PersistentData__SetValue(g + 0x15c, a, b, CGameMgr_FindLevel(g, c), k); ts_PushInt(p, i, k); if (o1 && a) delete[] a; if (o2 && b) delete[] b; if (o3 && c) delete[] c; }
