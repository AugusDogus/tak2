#include "port/types.h"
extern "C" void fn_80308604(char* p, F32* x, F32* z) { if (PORT_F(S32, p, 0x110)) { F32* m = PORT_F(GP(F32), p, 0x10c); F32* v = (F32*)(p + 0x114); F32* o = PORT_F(GP(F32), p, 0x108); *x = v[0] * m[0] + v[1] * m[3] + v[2] * m[6] + o[0]; *z = v[0] * m[2] + v[1] * m[5] + v[2] * m[8] + o[2]; } else { *x = PORT_F(GP(F32), p, 0x108)[0]; *z = PORT_F(GP(F32), p, 0x108)[2]; } }
