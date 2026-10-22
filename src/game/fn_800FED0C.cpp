#include "port/types.h"
extern "C" F32 lbl_8035EEAC[];
extern "C" F32 lbl_8035EEB0[];
extern "C" void fn_800FED0C(char* p, int m) { if (!(PORT_F(F32, p, 0xcc) > lbl_8035EEAC[0]) && m != 1) return; if (PORT_F(U32, p, 0x14) & 0x1000000) return; PORT_F(F32, p, 0xf0) = lbl_8035EEB0[0]; }
