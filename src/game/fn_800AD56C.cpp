#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, char*, int, int);
extern "C" void fn_800AD56C(char* p, int a) { if (!PORT_F(S32, p, 0x418)) CEventDispatcher_Send(gEvents, 0x8001e, p + 0x47c, a, 0); }
