#include "port/types.h"
extern "C" GP(char) gWorld;
extern "C" char gEvents[];
extern "C" int Sfx_Play3DAtPos(const char*, char*, int);
extern "C" void CEventDispatcher_Send(char*, int, int, char*, char*);
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" void fn_800E7C10(char* p) { char* pl = ((PGlobals*)gWorld)->Get(PORT_F(U32, p, 0x2adc)); Sfx_Play3DAtPos("eject_drvr", p + 0x34, 0); CEventDispatcher_Send(gEvents, 0x1002c, 0, p, pl ? pl + 0x194 : 0); }
