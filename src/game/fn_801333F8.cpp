#include "port/types.h"
struct P3 { S32 x, y, z; };
extern "C" F32 lbl_80361728[];
extern "C" F32 lbl_8036172C[];
static inline U32 Exp(float x) { union { float f; unsigned i; } u;   /* host-local punning: plain unsigned (U32 is big-endian) */ u.f = x; return (u.i >> 23) & 0xff; }
static inline int Over(float x, float y) { U32 ex = Exp(x); if (!ex) return 1; return Exp(y) >= ex + 0x7f; }
extern "C" void fn_801333F8(char* p, F32* o1, F32* o2, float a, float b) { float s = a + b; if (Over(s, lbl_80361728[0])) { *(P3*)o2 = PORT_F(P3, PORT_F(GP(char), p, 0), 0x3a4); float z = lbl_8036172C[0]; o1[2] = z; o1[0] = z; o1[1] = z; return; } float inv = lbl_80361728[0] / s; o2[0] = inv * (b * PORT_F(F32, PORT_F(GP(char), p, 0), 0x3a4) + a * PORT_F(F32, p, 0x28b0)); float x = a * o2[0]; o2[2] = inv * (b * PORT_F(F32, PORT_F(GP(char), p, 0), 0x3ac) + a * PORT_F(F32, p, 0x28b8)); o1[0] = x; o1[2] = a * o2[2]; }
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: PPC_ARGS=f1=1e-30,f2=0.0
