#include "port/types.h"
extern "C" char lbl_80360A4C[];
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_80124038(char* p) { int one = 1; PORT_F(S32, p, 0x1a4) = one; char* b = p + 8; PORT_F(GP(char), b, 0x30) = p + 0x104; PORT_F(GP(char), b, 0x34) = p + 0x154; fn_801150F4(PORT_F(GP(char), p, 0), lbl_80360A4C, 1, 0); PORT_F(S32, p, 0x1a8) = one; }
