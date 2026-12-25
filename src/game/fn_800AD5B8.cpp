#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, char*, int, int);
extern "C" void fn_800AD5B8(char* p, int a) { CEventDispatcher_Send(gEvents, 0x8001f, p + 0x47c, a, 0); }
