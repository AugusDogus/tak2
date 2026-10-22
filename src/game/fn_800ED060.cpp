#include "port/types.h"
extern "C" F32 lbl_8035E098[];
extern "C" int fn_800ECCD0(char*, char*, float, float, float, float);
extern "C" int fn_800ED060(char* p, F32* a, F32* o1, F32* o2, char* r, float t) { F32* v = (F32*)(p + 0x18c); if (fn_800ECCD0(p, r, -v[0], -v[2], v[2], t) || fn_800ECCD0(p, r, a[0], a[2], v[2], t)) { PORT_F(F32, r, 0x24) = lbl_8035E098[0]; float h = PORT_F(F32, r, 0x20) * PORT_F(F32, p, 0x24); *o1 = h; *o2 = h + PORT_F(F32, p, 0x9c); *o1 = *o1 - PORT_F(F32, p, 0x9c); PORT_F(U8, r, 0x28) = 5; return 1; } return 0; }
// ppcdiff-run: PPC_RET=fn_800ECCD0=0
// ppcdiff-run: PPC_RET=fn_800ECCD0=1
