#include "port/types.h"
#include "game/vtab.h"
struct O { char pad[0xa0]; VS8(a) VS7(b) virtual void G(float); virtual void F(float); };
extern "C" F32 lbl_8035BFF8[];
extern "C" void fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800B86F8(char* p) { S32 z = PORT_F(S32, p, 0x960); if (z) return; switch (PORT_F(S32, p, 0x934)) { case 0: { fn_8023B8C8(p, 0x200, 0, 0, 0); O* o = (O*)(p + 0x40c); float k = lbl_8035BFF8[0]; PORT_F(F32, p, 0x4dc) = k; o->F(k); o->G(k); int b = 0; if (PORT_F(S32, o, 4)) b = 1; PORT_F(S32, p, 0x4b0) = b; fn_800B6808(p, 1); PORT_F(S32, o, 0x84) = z; PORT_F(S32, o, 0x90) = 1; break; } case 1: if (PORT_F(S32, p, 0x488)) { PORT_F(S32, p, 0x4b0) = z; fn_800B65C8(p, 1); } break; } }
// ppcdiff-run: PPC_POKE=a1+0x934=1,a1+0x488=1,a1+0x960=0
// ppcdiff-run: PPC_POKE=a1+0x934=1,a1+0x488=0,a1+0x960=0
// ppcdiff-run: PPC_POKE=a1+0x934=0,a1+0x410=0,a1+0x960=0
// ppcdiff-run: PPC_POKE=a1+0x934=0,a1+0x410=1,a1+0x960=0
// ppcdiff-run: PPC_POKE=a1+0x934=2,a1+0x960=0
