// ppcdiff-run: PPC_ARGS=a1=0x00010007,a2=3,f1=1.0,f2=2.0 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010008
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x6c]; F32 f74; F32 f78; F32 f7c; char b[0x30]; S32 ib0; char c[0x5c]; };
extern "C" {
extern GP(Ent) lbl_803D66E4[];
extern F32 lbl_80406F6C[];
extern char lbl_80406058[4];
float fn_801CDF9C(void* g, float a);
}
extern "C" int fn_80293540(unsigned h, int v, float a, float b)
{
    Ent* e = &lbl_803D66E4[0][h >> 16];
    if (e->id != h) return 0;
    float r = fn_801CDF9C(lbl_80406058, lbl_80406F6C[0]);
    e->ib0 = v;
    e->f78 = r;
    e->f74 = a;
    e->f7c = b;
    return 1;
}
