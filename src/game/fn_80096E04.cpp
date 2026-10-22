#include "port/types.h"
extern "C" GP(char) lbl_80405788;
extern "C" void fn_80260484(char*);
static inline bool On(char* q) { bool r = true; if (!PORT_F(S32, q, 0x80)) r = false; return r; }
extern "C" void fn_80096E04(void) { char* g = lbl_80405788; char* q = g + 0xcc; int n = PORT_F(S32, g, 0x178); if (On(q) + n > 0) fn_80260484(q); }
