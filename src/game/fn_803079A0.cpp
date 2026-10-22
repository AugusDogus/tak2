#include "port/types.h"
extern "C" void fn_80191044(char*, char*, int);
extern "C" void fn_803079A0(char* p, char* q) { fn_80191044(PORT_F(GP(char), q, 0x94) + 0x20, p + 0x2c, 0x14); }
