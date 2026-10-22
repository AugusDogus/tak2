// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
extern "C" F32 lbl_80365DD8[];
extern "C" void fn_80178238(char* p, char* q) { PORT_F(F32, q, 0x6c) = lbl_80365DD8[0]; if (!PORT_F(S32, q, 0x14)) { int f = -1; S32* e = (S32*)(q + 0x1c); for (int i = 0; i <= 7; i++, e += 2) { int k = e[1]; if (k == 1 || k == 3 || (k == 0 && e[0] != 0x14)) { f = i; break; } } if (f != -1) for (int i = f; i <= 7; i++) { } } PORT_F(S32, q, 0x70) = PORT_F(S32, p, 0x24); PORT_F(GP(char), p, 0x24) = q; }
