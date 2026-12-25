#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_803D527C[];
extern "C" int fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800D3024(char*);
extern "C" void fn_800B65C8(char*, int);
// The retail frame has room for a 12 to 16 byte local that no code uses; its real type is not known.
extern "C" void fn_800C1CC4(char* p) { Vec3f unused;  if (PORT_F(S32, p, 0x960)) return; int s = PORT_F(S32, p, 0x934); switch (s) { case 0: fn_8023B8C8(p, 0x1000, 0, 0, 0); fn_800B6808(p, 1); PORT_F(S32, p, 0x960) = 1; PORT_F(F32, p, 0x964) = lbl_803D527C[0]; break; case 1: fn_800D3024(p); fn_800B6808(p, 5); PORT_F(S32, p, 0x960) = 1; PORT_F(F32, p, 0x964) = lbl_803D527C[0]; break; case 5: fn_800B65C8(p, 1); break; } }
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=5
