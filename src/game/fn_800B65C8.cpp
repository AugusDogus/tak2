#include "port/types.h"
extern "C" F32 lbl_803D527C[];
extern "C" F32 lbl_8035BEA4[];
extern "C" void fn_800B6808(char*, int);
extern "C" S32 fn_800DA568(char*, int, int);
extern "C" void fn_800B65C8(char* p, int s) { if (PORT_F(S32, p, 0x96c)) return; if (PORT_F(S32, p, 0x824) == 6 && PORT_F(S32, p, 0x904) && s != 5 && s != 0x10) return; PORT_F(S32, p, 0x92c) = PORT_F(S32, p, 0x928); if (s == PORT_F(S32, p, 0x92c)) return; if (s == 0) { PORT_F(S32, p, 0x930) = -1; PORT_F(S32, p, 0x92c) = -1; } PORT_F(S32, p, 0x974) = 0; PORT_F(S32, p, 0x960) = 0; fn_800B6808(p, 0); PORT_F(S32, p, 0x928) = s; PORT_F(F32, p, 0x950) = lbl_803D527C[0]; char* a = PORT_F(GP(char), p, 0xa7c); S32 r = (S32)PORT_ADDR(a); if (a) r = fn_800DA568(a, s, -1); PORT_F(S32, p, 0x940) = r; int c = PORT_F(S32, p, 0x928); if (c == 5) PORT_F(F32, p, 0x830) = lbl_8035BEA4[0]; else if (c == 0x13) PORT_F(S32, p, 0x96c) = 1; }
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3,a1+0xa7c=0
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3
// ppcdiff-run: PPC_ARGS=a2=0x13 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3,a1+0xa7c=0
// ppcdiff-run: PPC_ARGS=a2=0x10 PPC_POKE=a1+0x96c=0,a1+0x824=6,a1+0x904=1,a1+0x928=3
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x96c=0,a1+0x824=6,a1+0x904=1,a1+0x928=4
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x96c=1
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x96c=0,a1+0x824=6,a1+0x904=0,a1+0x928=3
