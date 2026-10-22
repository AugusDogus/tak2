#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS2(b) virtual void Run(S32, S32, S32, S32, S32, float, float, float, float, float, float, float, float); };
// pass-through: the original leaves r4-r8 and f1-f8 untouched for the virtual call (no direct callers: a virtual/callback entry), so the
// caller's arguments reach the callee; the callee's arity is unknown here, so they are declared and forwarded (same code).
extern "C" void fn_801126A4(char* p, S32 pa4, S32 pa5, S32 pa6, S32 pa7, S32 pa8, float pf1, float pf2, float pf3, float pf4, float pf5, float pf6, float pf7, float pf8) { if (PORT_F(S32, p, 0x368)) PORT_F(GP(V), p, 0x408)->Run(pa4, pa5, pa6, pa7, pa8, pf1, pf2, pf3, pf4, pf5, pf6, pf7, pf8); }
