#include "port/types.h"
extern "C" double lbl_8035CEF0[];
extern "C" void fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800D07BC(char* p) { char pad[16]; switch (PORT_F(S32, p, 0x934)) { case 0: if (PORT_F(S32, p, 0x824) == 5) fn_8023B8C8(p, 0x1200, 0, 0, 0); fn_800B6808(p, 1); break; case 1: if (PORT_F(S32, p, 0x500) || PORT_F(F32, p, 0x58c) > lbl_8035CEF0[0]) fn_800B6808(p, 5); break; case 5: fn_800B65C8(p, 1); break; } }
// ppcdiff-run: PPC_POKE=a1+0x934=0,a1+0x824=5
// ppcdiff-run: PPC_POKE=a1+0x934=0,a1+0x824=3
// ppcdiff-run: PPC_POKE=a1+0x934=1,a1+0x500=1
// ppcdiff-run: PPC_POKE=a1+0x934=1,a1+0x500=0,a1+0x58c=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x934=1,a1+0x500=0,a1+0x58c=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x934=5
