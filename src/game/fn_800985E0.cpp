#include "port/types.h"
extern "C" int ts_PopInt(char*, int);
extern "C" void ts_PushInt(char*, int, int);
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" void List__Contains(char* p, int i) { int v = ts_PopInt(p, i); char* t = PORT_PTR(char, ts_PopInt(p, i)); int f = 0; for (int k = 0; k < PORT_F(S32, t, 4); k++) if (v == (*PORT_F(GP(A), t, 0))[k]) { f = 1; break; } ts_PushInt(p, i, f); }
