#include "port/types.h"
extern "C" char gEvents[];
extern "C" int ts_PopInt(char*, int);
extern "C" void CEventDispatcher_Send(char*, int, int, int, int);
extern "C" void AvatarTriggerEvent(char* p, int b) { CEventDispatcher_Send(gEvents, ts_PopInt(PORT_F(GP(char), p, 0x80), b), 0, 0, 0); }
