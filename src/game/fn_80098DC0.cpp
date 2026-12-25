#include "port/types.h"
extern "C" GP(char) gWorld;
extern "C" GP(char) gGame;
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int ts_PopInt(char*, int);
extern "C" int PersistentData__AddValue(char*, char*, char*, int, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void PersistentData__Add(char* p, int i) { S32 o1, o2; char* a = ts_PopString(p, i, &o1); char* b = ts_PopString(p, i, &o2); int k = ts_PopInt(p, i); ts_PushInt(p, i, PersistentData__AddValue(gGame + 0x15c, a, b, PORT_F(S32, PORT_F(GP(char), gWorld, 0x3a0), 4), k)); if (o1 && a) delete[] a; if (o2 && b) delete[] b; }
