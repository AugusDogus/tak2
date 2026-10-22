#include "port/types.h"
extern "C" F32 lbl_8035A154[];
extern "C" void fn_801E3D78(char*, int);
extern "C" void fn_8009A874(char* p, int f) { fn_801E3D78(p, f); if (f) PORT_F(F32, p, 0x534) = lbl_8035A154[0]; else { float v = PORT_F(F32, p, 0x4ec); PORT_F(S32, p, 0x500) = f; PORT_F(F32, p, 0x534) = v; PORT_F(U32, PORT_F(GP(char), p, 0x80), 0x104) &= ~0x10000000; } }
