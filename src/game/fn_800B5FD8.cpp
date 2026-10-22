#include "port/types.h"
extern "C" char lbl_8035BB20[];
extern "C" char lbl_8035BE70[];
extern "C" F32 lbl_8035BE7C[];
extern "C" F32 lbl_8035BE80[];
extern "C" int fn_8023B99C(char*, char*);
extern "C" int fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_8023BD50(char*, int, int);
extern "C" void fn_800B5FD8(char* p) { int z = PORT_F(S32, p, 0x874); if (z) return; int b = fn_8023B99C(p, lbl_8035BB20); float k = lbl_8035BE80[0]; fn_8028D774(lbl_8035BE70, p + 0x34, 0, 0, 0, 0, lbl_8035BE7C[0], k, k, k, 0, -1, z, z); fn_8023BD50(p, b, 1); PORT_F(S32, p, 0x874) = 1; }
