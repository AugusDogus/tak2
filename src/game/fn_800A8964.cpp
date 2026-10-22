#include "port/types.h"
extern "C" const F32 lbl_8035ACCC[];
extern "C" const F32 lbl_8035ACD0[];
static inline unsigned Exp(float x) { union { float f; unsigned i; } u; u.f = x; return (u.i >> 23) & 0xff; }
static inline int Over(float x, float y) { unsigned ex = Exp(x); if (!ex) return 1; return Exp(y) >= ex + 0x7f; }
extern "C" void fn_800A8964(char* p, F32* o1, F32* o2, F32* o3, float a, float b, float c, float d) { *o1 = (a - PORT_F(F32, p, 0x4b0)) / PORT_F(F32, PORT_F(GP(char), p, 0x40c), 0x10); if (!Over(a, b)) { *o2 = b / a; float a2 = a * a; float t = d - c * a; *o3 = t; if (!Over(a2, t)) { *o3 = *o3 / a2; return; } } *o2 = lbl_8035ACCC[0]; *o3 = lbl_8035ACD0[0]; }
// ppcdiff-run: PPC_ARGS=f1=2.0,f2=1.0,f3=1.0,f4=1.0
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0
// ppcdiff-run: PPC_ARGS=f1=1e-30,f2=1e30
// ppcdiff-run: PPC_ARGS=f1=1e-20,f2=1.0,f3=0.0,f4=1e20
