// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" F32 lbl_80360A5C[];
extern "C" F32 lbl_80360A60[];
extern "C" void fn_80123E18(char* p, float a, float b) { if (__builtin_fabsf(a) < lbl_80360A5C[0]) a = lbl_80360A60[0]; char* q = PORT_F(GP(char), p, 0xf0); PORT_F(S32, q, 0x568) = 0; PORT_F(F32, q, 0x564) = -a * PORT_F(F32, PORT_F(GP(char), q, 0xc), 0); q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x5bc)) PORT_F(F32, q, 0x56c) = lbl_80360A60[0]; else PORT_F(F32, q, 0x56c) = b * PORT_F(F32, PORT_F(GP(char), q, 0xc), 8); }
