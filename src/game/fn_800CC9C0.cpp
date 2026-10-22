#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x890=0x3f800000,a1+0x894=0xbf800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x890=0xbf800000,a1+0x894=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1
#include "game/vtab.h"
struct P3 { S32 x, y, z; };
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" F32 lbl_8035CBD0[];
extern "C" const F32 lbl_803D527C[];
extern "C" P3 lbl_803D613C;
extern "C" void fn_800D0D1C(char*);
extern "C" void fn_800D16B4(char*, float);
extern "C" void fn_80252418(char*);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800CC9C0(char* p) { switch (PORT_F(S32, p, 0x934)) { case 0: fn_800D0D1C(p); ((V*)p)->F(1); fn_800D16B4(p, lbl_8035CBD0[0]); fn_80252418(p); PORT_F(P3, p, 0x64) = lbl_803D613C; PORT_F(F32, p, 0x890) = lbl_803D527C[0] + lbl_8035CBD0[0]; fn_800B6808(p, 1); break; case 1: if (!(PORT_F(F32, p, 0x890) >= lbl_803D527C[0])) { fn_800B65C8(p, 5); PORT_F(U32, p, 0x974) |= 1; } break; } }
