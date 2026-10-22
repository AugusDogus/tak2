#include "port/types.h"
extern "C" const F32 lbl_8035C564[];
extern "C" F32 lbl_803D527C[];
extern "C" void fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800C171C(char* p) { if (PORT_F(S32, p, 0x960)) return; switch (PORT_F(S32, p, 0x934)) { case 0: { int one = 1; PORT_F(S32, p, 0xa28) = one; PORT_F(F32, p, 0xa30) = PORT_F(F32, p, 0x91c); PORT_F(F32, p, 0xa34) = lbl_8035C564[0]; fn_8023B8C8(p, 0x500, 1, 0, 0); fn_800B6808(p, 1); PORT_F(S32, p, 0x960) = one; PORT_F(F32, p, 0x964) = lbl_803D527C[0]; break; } case 1: { float k = lbl_8035C564[0]; if (!(PORT_F(F32, PORT_F(GP(char), p, 0x908), 0x21c) > k)) { fn_8023B8C8(p, 0xd00, 0, 0, 0); break; } PORT_F(F32, p, 0xa30) = PORT_F(F32, p, 0x91c); PORT_F(F32, p, 0xa34) = k; PORT_F(S32, p, 0xa28) = 1; if (!(PORT_F(F32, p, 0x918) > PORT_F(F32, p, 0x850))) fn_800B6808(p, 0); else fn_800B65C8(p, 7); break; } } }
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500960=0,0x92500934=1,0x92500908=0x92600000,0x9260021c=0x7f000000,0x92500918=0x3f800000,0x92500850=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500960=0,0x92500934=1,0x92500908=0x92600000,0x9260021c=0x7f000000,0x92500918=0,0x92500850=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500960=0,0x92500934=1,0x92500908=0x92600000,0x9260021c=0xff000000
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3
