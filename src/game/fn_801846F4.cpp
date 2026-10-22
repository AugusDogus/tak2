#include "port/types.h"
extern "C" F32 lbl_803738DC[];
extern "C" const F32 lbl_80406F6C;
extern "C" void fn_801846F4(char* p) { float k = lbl_803738DC[0]; PORT_F(F32, p, 0x3c) = k / PORT_F(F32, p, 0x38); PORT_F(F32, p, 0x44) = k / PORT_F(F32, p, 0x40); PORT_F(F32, p, 0x34) = PORT_F(F32, p, 0x30) * lbl_80406F6C; }
