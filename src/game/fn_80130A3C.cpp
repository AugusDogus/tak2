#include "port/types.h"
extern "C" void fn_80146D00(char*, int);
extern "C" void fn_80130A3C(char* p, int v) { fn_80146D00(PORT_F(GP(char), p, 0) + 0x115c, 0x11); PORT_F(S32, PORT_F(GP(char), p, 0), 0x13d0) = v; }
