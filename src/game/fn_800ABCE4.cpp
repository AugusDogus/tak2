#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5CFC=0x10,0x803C5D00=0xf0,0x92100000=0x10,a1+0x520=1,a1+0x524=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5CFC=0x10,0x803C5D00=0xf0,0x92100000=0x10,a1+0x520=0,a1+0x524=1
struct M { S32 v, m; };
extern "C" M lbl_803C5CFC[];
extern "C" int fn_802C1648(int, Vec3f*, Vec3f*);
extern "C" void fn_800AB214(char*, char*, Vec3f*, int);
extern "C" void fn_800ABCE4(char* p, char* q, int r) { if (PORT_F(S32, p, 0x520) && (PORT_F(S32, q, 0) & lbl_803C5CFC[0].m) == lbl_803C5CFC[0].v) { PORT_TEMP0(Vec3f, a); PORT_TEMP0(Vec3f, b); if (fn_802C1648(r, &a, &b)) fn_800AB214(p, q, &b, 0); } }
