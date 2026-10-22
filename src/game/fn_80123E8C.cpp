#include "port/types.h"
extern "C" char lbl_80360A4C[];
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_80123EF0(char*);
extern "C" void fn_80123E8C(char* p) { char* b = p + 8; PORT_F(GP(char), b, 0x30) = p + 0x134; PORT_F(GP(char), b, 0x34) = p + 0x114; fn_801150F4(PORT_F(GP(char), p, 0), lbl_80360A4C, 2, 0); PORT_F(S32, p, 0x1a4) = 2; fn_80123EF0(p); }
