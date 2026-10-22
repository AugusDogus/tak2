#include "port/types.h"
extern "C" GP(char) lbl_80405788;
extern "C" void fn_802AB564(char*, int, int);
static inline bool On(char* g) { bool r = true; if (!PORT_F(S32, g, 0x14c)) r = false; return r; }
extern "C" void fn_80096E4C(char* p, int b) { char* g = lbl_80405788; int f = 0; int n = PORT_F(S32, g, 0x178); if (On(g) + n > 0) f = 1; fn_802AB564(p, b, f); }
