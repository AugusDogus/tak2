// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
struct R { S32 w[5]; };
extern "C" void fn_8017F3E4(char*, char*, char*, char*);
extern "C" int fn_8017F4A0(char* p, char* s, int f) { if (f) fn_8017F3E4(p, s, p + 0x10, p + 8); else fn_8017F3E4(p, s, p + 0x14, p + 0xc); R* n = new R[PORT_F(S32, p, 8) * PORT_F(S32, p, 0xc)]; int rows = PORT_F(S32, p, 8), cols = PORT_F(S32, p, 0xc); if (f) rows--; else cols--; for (int i = 0; i < rows; i++) { if (cols > 0) { R* src = PORT_F(GP(R), p, 4) + i * cols; R* dst = n + i * PORT_F(S32, p, 0xc); for (int j = 0; j < cols; j++) *dst++ = *src++; } } if (PORT_F(GP(R), p, 4)) delete[] PORT_F(GP(R), p, 4); PORT_F(GP(R), p, 4) = n; return 1; }
