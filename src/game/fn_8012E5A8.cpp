#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, int, int, char*);
extern "C" void fn_8012E5A8(char* p) { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5ba8); if (o) { CEventDispatcher_Send(gEvents, 0x2000c, 0, 0, o + 0x194); PORT_F(S32, PORT_F(GP(char), p, 0), 0x5ba8) = 0; } }
