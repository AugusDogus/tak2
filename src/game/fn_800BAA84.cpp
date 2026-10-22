#include "port/types.h"
extern "C" void fn_800B6A34(char*, int);
extern "C" int fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800BAA84(char* p) { if (PORT_F(S32, p, 0x960)) return; switch (PORT_F(S32, p, 0x934)) { case 0: fn_800B6A34(p, 0); fn_8023B8C8(p, 0x100, 0, 0, 0); fn_800B6808(p, 1); break; case 1: if (PORT_F(F32, p, 0x918) < PORT_F(F32, p, 0x838)) fn_800B65C8(p, 2); break; } }
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x3f800000,a1+0x838=0x40000000
