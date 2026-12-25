#include "port/types.h"
extern "C" F32 lbl_80360A68[];
extern "C" void MidDive(char* p) { PORT_F(F32, p, 0x1e0) = lbl_80360A68[0]; PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x560) = 1; }
