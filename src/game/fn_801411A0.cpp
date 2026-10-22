#include "port/types.h"
extern "C" void fn_801411A0(char* p) { char* b = p + 8; PORT_F(S32, p, 0x134) = 0; PORT_F(GP(char), b, 0x3c) = p + 0x110; PORT_F(GP(char), p, 8) = p + 0x120;
PORT_F(GP(char), b, 0x18) = p + 0x120; PORT_F(GP(char), b, 0x30) = p + 0x120; PORT_F(GP(char), b, 0x84) = p + 0x120; PORT_F(GP(char), b, 0xe4) = p + 0xf4;
}
