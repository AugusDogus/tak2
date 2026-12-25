#include "port/types.h"
extern "C" GP(char) gWorld;
extern "C" GP(char) gGame;
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int fn_80054E80(char*, char*, char*, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void PersistentData__Get(char* p, int i) { S32 o1, o2; char* a = ts_PopString(p, i, &o1); char* b = ts_PopString(p, i, &o2); ts_PushInt(p, i, fn_80054E80(gGame + 0x15c, a, b, PORT_F(S32, PORT_F(GP(char), gWorld, 0x3a0), 4))); if (o1 && a) delete[] a; if (o2 && b) delete[] b; }
