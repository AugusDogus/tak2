#include "port/types.h"
extern "C" S32 lbl_803D525C[];
extern "C" S32 lbl_80405074;
extern "C" GP(char) lbl_80405070;
extern "C" void fn_800A0490(char*);
extern "C" void fn_8009FE00(void) { int f = lbl_803D525C[0]; if (f != lbl_80405074) { char* n = lbl_80405070; lbl_80405074 = f; while (n) { fn_800A0490(n); n = PORT_F(GP(char), n, 4); } } }
