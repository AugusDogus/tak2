// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xf0=0x81000000,0x81000008=0x01000000,0x81000030=0x82000000,0x81000034=0x83000000,0x83000000=0x00010000,0x82000004=5
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xf0=0x81000000,0x81000008=0x01000000,0x81000030=0x82000000,0x81000034=0x83000000,0x83000000=0x00000000,0x82000004=0x40000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; char c[0x1c]; GP(F32) v28; GP(char) v2c; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" float fn_802AB6B8(O* o, int i)
{
    Sl* s = o->s[i];
    float f = ((F32*)s->v30)[s->b8];
    if (s->v34[s->b8] == 1) f = (float)*(int*)&f;
    s->b8 = s->b8 - 1;
    return f;
}
