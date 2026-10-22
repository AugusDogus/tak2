#include "port/types.h"
extern "C" void fn_80146D00(char*, int);
extern "C" void fn_801309F8(char* p, int v) { fn_80146D00(PORT_F(GP(char), p, 0) + 0x115c, 0x10); PORT_F(S32, PORT_F(GP(char), p, 0), 0x13d0) = v; }
