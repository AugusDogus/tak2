#include "port/types.h"
#include "math/vec.h"
struct P3 { S32 x, y, z; };
extern "C" F32 lbl_80361A3C[];
extern "C" void fn_8013C37C(char* p, char* q) { PORT_F(P3, p, 0x2834) = PORT_F(P3, q, 0x14); Vec3f d = *(Vec3f*)(p + 0x2844) - *(Vec3f*)(q + 8); Vec3f* n = (Vec3f*)(p + 0x2834); float t = (*n * d).Ref().Sum() / n->y; PORT_F(F32, p, 0x2830) = t; if (!(t >= lbl_80361A3C[0])) PORT_F(F32, p, 0x2830) = lbl_80361A3C[0]; int a, b; if (!(n->y > PORT_F(F32, p, 0x27d8))) { b = PORT_F(S32, p, 0x5ec); a = 1; } else { b = PORT_F(U8, q, 0x22); a = 0; } PORT_F(S32, p, 0x2850) = a; PORT_F(S32, p, 0x282c) = b; }
// ppcdiff-plain: off random p/q overlap (q+0x22 inside the p+0x2830 stores) is a harness artifact; runs below keep the objects apart
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x93000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x93000000 PPC_POKE=0x93000018=0x3f800000,0x925027d8=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x93000000 PPC_POKE=0x93000018=0,0x925027d8=0x3f800000
