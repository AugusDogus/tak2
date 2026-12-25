#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" GP(char) const gWorld;
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, char*, char*, int);
extern "C" void fn_801115D8(char* p) { PORT_F(S32, p, 0x62d0) = 1; PORT_F(V3, p, 0x6190) = PORT_F(V3, p, 0x34); PORT_F(F32, p, 0x6280) = PORT_F(F32, p, 0x36c); switch (PORT_F(S32, PORT_F(GP(char), gWorld, 0x3a0), 4)) { case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x15: case 0x30: CEventDispatcher_Send(gEvents, 0x2005d, p + 0x34, p, 0); } }
