#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5CFC=0x10,0x803C5D00=0xf0,0x92100000=0x10,a1+0x520=1,a1+0x524=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5CFC=0x10,0x803C5D00=0xf0,0x92100000=0x10,a1+0x520=0,a1+0x524=1
struct M { S32 v, m; };
struct B1 { S32 w[4]; };
struct B2 { S32 w[5]; };
struct B9 { S32 w[9]; };
extern "C" M lbl_803C5CFC[];
extern "C" int fn_802C1648(int, B1*, B2*);
extern "C" void fn_800AB214(char*, char*, B2*, int);
extern "C" void fn_800ABCE4(char* p, char* q, int r) { if (PORT_F(S32, p, 0x520) && (PORT_F(S32, q, 0) & lbl_803C5CFC[0].m) == lbl_803C5CFC[0].v) { PORT_TEMP0(B9, tw); S32* t = tw.w; if (fn_802C1648(r, (B1*)t, (B2*)(t + 4))) fn_800AB214(p, q, (B2*)(t + 4), 0); } }
