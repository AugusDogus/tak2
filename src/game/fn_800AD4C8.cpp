#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, int, int, char*);
extern "C" void fn_800AD4C8(char* p, int a) { CEventDispatcher_Send(gEvents, 0x2001f, 0, a, p + 0x194); }
