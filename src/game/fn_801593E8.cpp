#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, int, char*, char*);
extern "C" void fn_801593E8(char* p) { if (PORT_F(S32, p, 0x1a8)) { char* o = PORT_F(GP(char), p, 0x1ac); PORT_F(S32, p, 0x1a8) = 0; CEventDispatcher_Send(gEvents, 0x2000d, 0, p, o ? o + 0x194 : 0); } }
