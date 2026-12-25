#include "port/types.h"
extern "C" char gEvents[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void CEventDispatcher_Send(char*, int, int, char*, char*);
extern "C" void fn_801592C8(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x5700, 0, 1, 0, 1); char* o = PORT_F(GP(char), p, 0x1ac); PORT_F(S32, p, 0x1a4) = 1; CEventDispatcher_Send(gEvents, 0x2000c, 0, p, o ? o + 0x194 : 0); PORT_F(S32, p, 0x1b0) = PORT_F(S32, p, 0x1ac); } }
