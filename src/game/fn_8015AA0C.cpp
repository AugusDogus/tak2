#include "port/types.h"
extern "C" void fn_8015AA0C(char* p) { char* b = p + 8; PORT_F(GP(char), b, 0xe4) = p + 0x120; PORT_F(GP(char), b, 0x30) = p + 0x130; PORT_F(GP(char), b, 0) = p + 0x140; }
