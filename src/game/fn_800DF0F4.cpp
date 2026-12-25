#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_SendTo(char*, int, int, char*, int);
struct A { S32 v[3]; S32& operator[](int i) { return v[i]; } };
extern "C" void fn_800DF0F4(char* p, int v) { A& a = *(A*)(p + 0x8c4); int i = PORT_F(S32, p, 0x7c8) % 3; if (a[i]) CEventDispatcher_SendTo(gEvents, 0x200f1, 0, p, a[i]); a[i] = v; PORT_F(S32, p, 0x7c8) = PORT_F(S32, p, 0x7c8) + 1; }
