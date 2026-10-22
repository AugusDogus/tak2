// ppcdiff-run: PPC_POKE=0x803D62C0=0x81000000,0x810000c8=0x00010005 PPC_ARGS=a2=0x00010005
// ppcdiff-run: PPC_POKE=0x803D62C0=0x81000000,0x810000c8=0x00010006 PPC_ARGS=a2=0x00010005
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; V p10; char b[0xac]; };
extern "C" { extern GP(Ent) lbl_803D62C0[]; extern V lbl_803D613C; }
extern "C" void fn_80291928(V* out, unsigned h)
{
    Ent* e = &lbl_803D62C0[0][h >> 16];
    if (e->id != h) *out = lbl_803D613C;
    else *out = e->p10;
}
