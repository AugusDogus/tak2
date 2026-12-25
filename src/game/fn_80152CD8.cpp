#include "port/types.h"
struct M { S32 v, m; };
extern "C" M kClass_Simple[];
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, int, char*, char*);
extern "C" void fn_80152CD8(char* p, char* o) { if ((PORT_F(S32, o, 0) & kClass_Simple[0].m) == kClass_Simple[0].v) CEventDispatcher_Send(gEvents, 0x20014, PORT_F(S32, p, 0), p, o ? o + 0x194 : 0); }
