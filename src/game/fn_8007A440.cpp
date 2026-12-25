#include "port/types.h"
extern "C" {
extern char gEvents[];
void CEventDispatcher_Send(char*, int, void*, void*, int);
}
// Post message 0x100ca about this object.
extern "C" void fn_8007A440(void* o)
{
    CEventDispatcher_Send(gEvents, 0x100ca, o, o, 0);
}
