#include "port/types.h"
extern "C" const F32 lbl_8035D1E4[];
extern "C" void fn_801BAC74(char*);
extern "C" void fn_800D2E30(char* p, float v) { if (!PORT_F(GP(char), p, 0xa78)) return; GP(char) nx; do { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0xa78), 0); nx = PORT_F(GP(char), PORT_F(GP(char), p, 0xa78), 4); if (o) { bool b = false; if (PORT_F(S32, o, 0x8c) && PORT_F(S32, o, 0x90) <= 0) b = true; if (!b) { o = PORT_F(GP(char), PORT_F(GP(char), p, 0xa78), 0); if (!PORT_F(S32, o, 0x360)) PORT_F(F32, o, 0x354) = lbl_8035D1E4[0]; PORT_F(F32, o, 0x350) = v; } } fn_801BAC74(PORT_F(GP(char), p, 0xa78)); PORT_F(GP(char), p, 0xa78) = nx; } while (nx); }
