#include "port/types.h"
extern "C" F32 lbl_8035C2B8[]; extern "C" F32 lbl_803D527C[];
extern "C" char lbl_8035C2A8[];
extern "C" int fn_801C0BA4(char*, char*, int); extern "C" void fn_800D6EF8(char*); extern "C" void fn_800D7150(char*); extern "C" int fn_8023B8C8(char*, int, int, int, int); extern "C" void fn_800B6808(char*, int); extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800BCA20(char* p) { if (PORT_F(S32, p, 0x960)) return; switch (PORT_F(S32, p, 0x934)) { case 0: if (PORT_F(S32, p, 0x894) <= 2) { fn_801C0BA4(lbl_8035C2A8, p, 0); fn_800D6EF8(p); } else { fn_800D7150(p); fn_8023B8C8(p, 0xe00, 0, 0, 0); fn_800B6808(p, 1); } break; case 1: { float x = PORT_F(F32, p, 0x918); if (x - lbl_8035C2B8[0] < PORT_F(F32, p, 0x848)) fn_800B65C8(p, 7); else if (x > PORT_F(F32, p, 0x838)) fn_800B65C8(p, 1); else if (lbl_803D527C[0] > PORT_F(F32, p, 0x890)) fn_800B6808(p, 0); break; } } }
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x894=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x894=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0,a1+0x848=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x848=0,a1+0x838=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x848=0,a1+0x838=0x42f00000,a1+0x890=0xc2c80000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x848=0,a1+0x838=0x42f00000,a1+0x890=0x7f000000
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=2
