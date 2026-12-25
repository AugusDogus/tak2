// ppcdiff-run: PPC_ARGS=a2=5
// ppcdiff-run: PPC_ARGS=a2=-5
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1,0x80377EC4=0x1000,a1+0x198=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1cc=1,0x80377EC4=0x1000,a1+0x198=0xbf800000
#include "port/types.h"
struct T { U32 f; S32 a, b; };
extern "C" T lbl_80377EB8[];
struct R { F32 v; S32 a, b; };
struct P { char pad[0x18c]; R r[2]; char pad1a4[0x28]; S32 cur; };
extern "C" int fn_8011ABD4(P* p, int d, S32* out)
{
    int i = p->cur;
    int found = 0;
    for (int n = 1; n <= 1; n++) {
        i += d;
        if (i > 1) { i = 1; *out = 1; }
        if (i <= 0) { i = 1; *out = 1; }
        if ((lbl_80377EB8[i].f & 0x1000) && p->r[i].v > 0.0f) { found = 1; break; }
    }
    if (found) return i;
    return 0;
}
