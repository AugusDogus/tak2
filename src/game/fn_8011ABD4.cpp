#include "port/types.h"
struct T { U32 f; S32 a, b; };
extern "C" T lbl_80377EB8[];
struct R { F32 v; S32 a, b; };
extern "C" F32 lbl_8036007C[];
extern "C" int fn_8011ABD4(char* p, int d, S32* out) { float k = lbl_8036007C[0]; R* r = (R*)(p + 0x18c); int i = PORT_F(S32, p, 0x1cc); int found = 0; for (int n = 1; n <= 1; n++) { i += d; if (i > 1) { i = 1; *out = i; } if (i <= 0) { i = 1; *out = i; } if ((lbl_80377EB8[i].f & 0x1000) && r[i].v > k) { found = 1; break; } } if (found) return i; return 0; }
// ppcdiff-run: PPC_ARGS=a2=5
// ppcdiff-run: PPC_ARGS=a2=-5
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1,0x80377EC4=0x1000,a1+0x198=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1,0x80377EC4=0x1000,a1+0x198=0xbf800000
