#include "port/types.h"
extern "C" GP(char) lbl_80405070;
extern "C" int fn_800A0774(char*, int);
extern "C" void fn_800A0804(char*, int);
extern "C" void fn_8009FC10(char*, int);
extern "C" void fn_8009FD68(int v) { for (char* n = lbl_80405070; n; n = PORT_F(GP(char), n, 4)) { if (fn_800A0774(n, v)) { fn_800A0804(n, v); if (PORT_F(S32, n, 0x18) > 0) return; if (n == lbl_80405070) lbl_80405070 = PORT_F(GP(char), n, 4); if (n) fn_8009FC10(n, 3); return; } } }
