// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80366214[];
extern "C" float fn_80119DF0(float, float, char*);
extern "C" float fn_80140E24(char*, int, int);
extern "C" void fn_8017CE34(char* p, float x) { if (PORT_F(S32, p, 0x15c)) { if (!(x >= lbl_80366214[0])) x = lbl_80366214[0]; } else if (PORT_F(S32, p, 0x160)) { if (!(x <= lbl_80366214[0])) x = lbl_80366214[0]; } float k = lbl_80366214[0]; Vec3f v(x, k, k); float a = fn_80119DF0(v.x, k, p); float l = v.Length(); char* q = PORT_F(GP(char), p, 0xf0); float s = fn_80140E24(q + 0x128, PORT_F(S32, q, 0x282c), PORT_F(S32, q, 0x2824)); q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, q, 0x27fc) = a; PORT_F(S32, q, 0x27f4) = 2; PORT_F(F32, q, 0x27f8) = l * s; }
