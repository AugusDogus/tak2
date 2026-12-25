#include "port/types.h"
extern "C" char gEvents[];
extern "C" void fn_800939F8(char*, int);
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void CEventDispatcher_Send(char*, int, int, char*, int);
extern "C" void fn_800E16F4(char* p) { if (!PORT_F(S32, p, 0x9cc)) { fn_800939F8(p, 0); CActor_StartAnimation(p, 0x300, 1, 0, 0); CEventDispatcher_Send(gEvents, 0x800f8, 0, p, 0); PORT_F(S32, p, 0x9cc) = 1; } }
