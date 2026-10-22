#include "port/types.h"
extern "C" GP(char) lbl_8040513C;
extern "C" F32 lbl_80362EAC[];
extern "C" char* fn_80149DD0(char*, int, int);
extern "C" void fn_80140F9C(char* p, int b, F32* x, F32* y) { char* r = fn_80149DD0(lbl_8040513C, PORT_F(S32, PORT_F(GP(char), p, 0), 0x14), b); if (r) { *x = PORT_F(F32, r, 0); *y = PORT_F(F32, r, 4); } else { float k = lbl_80362EAC[0]; *x = k; *y = k; } }
