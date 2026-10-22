#include "port/types.h"
extern "C" F32 lbl_8035D37C[];
extern "C" F32 lbl_8035D380[];
extern "C" void fn_800DA96C(char* p) { float o = lbl_8035D37C[0]; F32* m = (F32*)(p + 0xc4); m[0] = o; float z = lbl_8035D380[0]; m[15] = o; m[1] = z; m[2] = z; m[3] = z; m[4] = z; m[5] = o; m[6] = z; m[7] = z; m[8] = z; m[9] = z; m[10] = o; m[11] = z; m[12] = z; m[13] = z; m[14] = z; PORT_F(S32, p, 0xbc) = 1; PORT_F(F32, p, 0xb4) = o; PORT_F(S32, p, 0xc0) = 0; PORT_F(F32, p, 0xb8) = o; PORT_F(F32, p, 0x48) = z; F32* a = (F32*)(p + 0x104); a[0] = z; a[2] = z; a[1] = z; F32* b = (F32*)(p + 0x110); b[0] = z; b[2] = z; b[1] = z; PORT_F(S32, p, 0x54) = 0; }
