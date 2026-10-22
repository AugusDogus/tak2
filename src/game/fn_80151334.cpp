#include "port/types.h"
extern "C" void fn_80151334(char* p) { char* b = p + 8; PORT_F(GP(char), b, 0x30) = p + 0x110; PORT_F(GP(char), b, 0x34) = p + 0x120; PORT_F(GP(char), b, 0xe4) = p + 0xf4; }
