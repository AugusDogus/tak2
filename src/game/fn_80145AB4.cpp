#include "port/types.h"
extern "C" void fn_80145AB4(char* p) { char* b = p + 0x10;
PORT_F(GP(char), b, 0x30) = p + 0xf8; PORT_F(GP(char), b, 0x3c) = p + 0x108; PORT_F(GP(char), b, 0x40) = p + 0x118; PORT_F(GP(char), p, 0x10) = p + 0x128; PORT_F(GP(char), b, 0xe4) = p + 0x138;
}
