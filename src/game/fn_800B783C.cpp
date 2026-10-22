#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5E8C[];
extern "C" F32 lbl_8035BFD0[];
extern "C" void fn_800B65C8(char*, int);
extern "C" int fn_800B783C(char* p, char* q) { if (PORT_F(S32, p, 0x928) == 0x17 && (PORT_F(S32, PORT_F(GP(char), p, 0x94c), 0) & lbl_803C5E8C[0].m) != lbl_803C5E8C[0].v) return 1; switch (PORT_F(S32, q, 0x824)) { case 1: if (PORT_F(S32, p, 0x824)) return 0; PORT_F(F32, p, 0x830) = lbl_8035BFD0[0]; fn_800B65C8(p, 5); return 1; case 6: case 7: return 1; } return 0; }
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=1,a1+0x824=0
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=1,a1+0x824=1
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=6
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=8
// ppcdiff-run: PPC_POKE=a1+0x928=0x17
