#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=5 PPC_POKE=a1+0x410=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=7 PPC_POKE=a1+0x410=7 PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct R { F32 a[2]; char pad[0x28]; F32 b[2]; char pad2[0x58]; };
struct P { char pad[0x478]; R r[2]; };
extern "C" void fn_80207B1C(char*, int);
extern "C" void fn_800A53F4(char* p, int v) { fn_80207B1C(p, v); if (v && v == PORT_F(S32, p, 0x410)) { PORT_F(S32, p, 0x414) = v; PORT_F(S32, p, 0x410) = 0; for (int i = 0; i <= 1; i++) { F32* s = (F32*)(p + i * 0x90 + 0x478); for (int k = 0; k < 2; k++) { float a = s[k], b = s[k + 2]; s[k + 12] = a; s[k + 14] = b; } } } }
