#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_SendTo(char*, int, char*, char*, int);
extern "C" void fn_8009B680(char* p) { int h = PORT_F(S32, p, 0x5cc); PORT_F(S32, p, 0x5fc) = 1; if (h) CEventDispatcher_SendTo(gEvents, 0xa0006, p, p, h); }
