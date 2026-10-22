// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" void fn_803073B0(char*, char*, char*, char*);
extern "C" int fn_8030746C(char* p, char* s, int f) { if (f) fn_803073B0(p, s, p + 0x10, p + 8); else fn_803073B0(p, s, p + 0x14, p + 0xc); U16* n = new U16[PORT_F(S32, p, 8) * PORT_F(S32, p, 0xc)]; int rows = PORT_F(S32, p, 8), cols = PORT_F(S32, p, 0xc); if (f) rows--; else cols--; for (int i = 0; i < rows; i++) { if (cols > 0) { U16* src = PORT_F(GP(U16), p, 4) + i * cols; U16* dst = n + i * PORT_F(S32, p, 0xc); for (int j = 0; j < cols; j++) *dst++ = *src++; } } if (PORT_F(GP(U16), p, 4)) delete[] PORT_F(GP(U16), p, 4); PORT_F(GP(U16), p, 4) = n; return 1; }
