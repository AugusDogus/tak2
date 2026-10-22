#include "port/types.h"
extern "C" const F32 lbl_8035C500[]; extern "C" F32 lbl_8035C504[]; extern "C" F32 lbl_803D527C[];
extern "C" void fn_8023B8C8(char*, int, int, int, int); extern "C" void fn_800B6808(char*, int); extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800C0EF4(char* p) { if (PORT_F(S32, p, 0x960)) return; switch (PORT_F(S32, p, 0x934)) { case 0: { int one = 1; PORT_F(S32, p, 0xa28) = one; PORT_F(S32, p, 0xa24) = one; PORT_F(F32, p, 0xa30) = PORT_F(F32, p, 0x91c); PORT_F(S32, p, 0x77c) = 0; PORT_F(F32, p, 0xa34) = lbl_8035C500[0]; fn_8023B8C8(p, 0xb00, 1, 0, 0); fn_800B6808(p, 1); PORT_F(S32, p, 0x960) = one; PORT_F(F32, p, 0x964) = lbl_803D527C[0]; break; } case 1: PORT_F(F32, p, 0xa30) = PORT_F(F32, p, 0x91c); PORT_F(F32, p, 0xa34) = lbl_8035C500[0]; PORT_F(S32, p, 0xa24) = 1; PORT_F(S32, p, 0xa28) = 1; if (!(PORT_F(F32, p, 0x918) > PORT_F(F32, p, 0x850))) fn_800B6808(p, 0); else if (PORT_F(F32, p, 0x918) > lbl_8035C504[0]) fn_800B65C8(p, 1); else fn_800B65C8(p, 7); break; } }
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500960=0,0x92500934=1,0x92500918=0x3f800000,0x92500850=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500960=0,0x92500934=1,0x92500918=0x7f000000,0x92500850=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500960=0,0x92500934=1,0x92500918=0,0x92500850=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3
