#include "port/types.h"
extern "C" F32 lbl_8035EEA8[];
extern "C" void fn_800FE91C(char* p, int m, float v) { if (__builtin_fabsf(v) < lbl_8035EEA8[0]) v = PORT_F(F32, p, 0x168); switch (m) { case 0: if (PORT_F(S32, p, 0x11c)) { PORT_F(F32, p, 0x114) = v; PORT_F(S32, p, 0x118) = 1; return; } break; case 1: PORT_F(S32, p, 0x11c) = m; break; case 2: if (PORT_F(S32, p, 0x118)) { v = PORT_F(F32, p, 0x114); PORT_F(S32, p, 0x118) = 0; } PORT_F(S32, p, 0x11c) = 0; break; } PORT_F(F32, p, 0x14c) = v; }
