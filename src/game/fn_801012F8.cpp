#include "port/types.h"
extern "C" void fn_801011E4(char*, int);
extern "C" void fn_801012F8(char* p) { fn_801011E4(p, PORT_F(S32, p, 0x158) ^ 1); }
