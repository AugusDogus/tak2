#include "port/types.h"
extern "C" GP(char) gWorld;
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, unsigned, char*, int);
extern "C" void fn_801554D0(char* p) { if (PORT_F(S32, PORT_F(GP(char), gWorld, 0x3a0), 4) == 0x28) { char* q = PORT_F(GP(char), p, 8); if (PORT_F(S32, PORT_F(GP(char), q, 0x5bf8), 0x1b8) != 10) CEventDispatcher_Send(gEvents, 0x80058, 0xdeadbeef, q, 0); } }
