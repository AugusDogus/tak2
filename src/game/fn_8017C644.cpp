#include "port/types.h"
extern "C" void fn_8017C644(char* p) { char* b = p + 8;
PORT_F(GP(char), b, 0xe4) = p + 0x110; PORT_F(GP(char), p, 8) = p + 0x130; PORT_F(GP(char), b, 0x3c) = p + 0x130; PORT_F(GP(char), b, 4) = p + 0x140; PORT_F(GP(char), b, 0x40) = p + 0x140; PORT_F(GP(char), b, 0x18) = p + 0x120;
}
