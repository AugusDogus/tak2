#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS3(b) virtual void Call(int, int, float, float, int, int, int); };
struct WA { GP(V) v[13]; }; struct O { char pad[0x40c]; WA w; };
extern "C" F32 lbl_8035FA7C[]; extern "C" char gEvents[];
extern "C" void CEventDispatcher_SendTo(char*, int, int, char*, char*); extern "C" void CEventDispatcher_Send(char*, int, int, char*, int);
extern "C" int fn_801148DC(char* p, char* o, int a, int b, int c, int u, int d, float x, float y) { PORT_F(F32, p, 0x6754) = lbl_8035FA7C[0]; bool busy = false; if (PORT_F(S32, o, 0x8c) && PORT_F(S32, o, 0x90) <= 0) busy = true; if (!busy) CEventDispatcher_SendTo(gEvents, 0x30037, 0, p, o); CEventDispatcher_Send(gEvents, 0x80037, 0, p, 0); if (PORT_F(F32, p, 0x224) == lbl_8035FA7C[0] && PORT_F(S32, p, 0x32c) != 12) ((O*)p)->w.v[PORT_F(S32, p, 0x32c)]->Call(b, c, y, x, a, -1, d); return 1; }
