#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, int, int, char*);
extern "C" void fn_800AD47C(char* p, int a) { if (!PORT_F(S32, p, 0x418)) CEventDispatcher_Send(gEvents, 0x2001e, 0, a, p + 0x194); }
