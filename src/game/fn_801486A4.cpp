#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" char gEvents[];
extern "C" int fn_801150AC(char*, int);
extern "C" void CEventDispatcher_Send(char*, int, GP(V)*, char*, int);
extern "C" void SetPickupObjectVisibility_801486A4(char* p, int pa4) { if (fn_801150AC(PORT_F(GP(char), p, 0), pa4)) { PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x64d8)->F(0); PORT_F(S32, PORT_F(GP(char), p, 0), 0x64d8) = 0; } else { char* g = PORT_F(GP(char), p, 0); GP(V) t = PORT_F(GP(V), g, 0x64d8); CEventDispatcher_Send(gEvents, 0xa0006, &t, g, 0); PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x64d8)->F(1); } }
