#include "port/types.h"
extern "C" const F32 lbl_8035F33C[];
extern "C" const F32 lbl_8035F340[];
extern "C" const F32 lbl_8035F344[];
extern "C" const F32 lbl_8035F348[];
extern "C" const F32 lbl_8035F34C[];
extern "C" void fn_80104D2C(char* p) { float z = lbl_8035F33C[0]; F32* a = (F32*)(p + 0x14); a[0] = z; a[1] = lbl_8035F340[0]; a[2] = z; F32* b = (F32*)(p + 0x20); b[0] = z; b[2] = z; b[1] = z; F32* c = (F32*)(p + 0x2c); c[0] = z; c[2] = z; c[1] = z; PORT_F(F32, p, 0x68) = z; PORT_F(F32, p, 0x40) = lbl_8035F344[0]; PORT_F(F32, p, 0x48) = lbl_8035F348[0]; PORT_F(S32, p, 0x38) = 2; PORT_F(F32, p, 0x50) = lbl_8035F34C[0]; PORT_F(S32, p, 0x60) = 0; PORT_F(F32, p, 0x54) = z; PORT_F(F32, p, 0x3c) = z; PORT_F(F32, p, 0x44) = z; PORT_F(F32, p, 0x4c) = z; PORT_F(F32, p, 0x58) = z; PORT_F(F32, p, 0x64) = z; }
