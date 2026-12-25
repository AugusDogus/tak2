#include "port/types.h"
extern "C" { extern char gEvents[]; void CEventDispatcher_Send(char* g, int f, int b, int c, int d); }
extern "C" void fn_8004F2DC(int a, int b) { CEventDispatcher_Send(gEvents, 0x80144, b, 0, 0); }
