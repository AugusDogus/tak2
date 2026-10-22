// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xf0=0x81000000,0x81000008=0x01000000,0x8100001c=0x82000000,0x81000034=0x83000000,0x81000030=0x84000000,0x84000004=0x85000000,0x82000038=1,0x83000000=0x00040000
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xf0=0x81000000,0x81000008=0x01000000,0x8100001c=0x82000000,0x81000034=0x83000000,0x81000030=0x84000000,0x84000004=0x85000000,0x82000038=0,0x83000000=0x00040000,0x84000004=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xf0=0x81000000,0x81000008=0x01000000,0x8100001c=0x82000000,0x81000034=0x83000000,0x81000030=0x84000000,0x84000004=0x85000000,0x82000038=0,0x83000000=0x00030000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a3=2
#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[8]; S32 v2c; S32 v30; S32 v34; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0xc]; GP(char) v2c; GP(F32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" { extern F32 lbl_803841E8[]; }
extern "C" int fn_802A895C(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    signed char idx = s->b8;
    if (s->v34[idx] == 4) {
        F32* p = (F32*)((S32*)s->v30)[idx];
        if (p) delete[] p;
    }
    unsigned char k = s->b8;
    float kk = lbl_803841E8[0];
    s->b8 = k - 1;
    s->v30[(signed char)k] = kk;
    return 0;
}
