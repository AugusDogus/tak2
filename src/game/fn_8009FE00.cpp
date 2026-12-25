#include "port/types.h"
extern "C" S32 gTime[];
extern "C" S32 lbl_80405074;
extern "C" GP(char) lbl_80405070;
extern "C" void Plant__ApplyParameters(char*);
extern "C" void Plant__RefreshParameters(void) { int f = gTime[0]; if (f != lbl_80405074) { char* n = lbl_80405070; lbl_80405074 = f; while (n) { Plant__ApplyParameters(n); n = PORT_F(GP(char), n, 4); } } }
