#include "port/types.h"
extern "C" void fn_80146CD8(char* p) { char* b = p + 0x120; PORT_F(GP(char), b, 0x1c) = p + 8; PORT_F(GP(char), b, 0x18) = p + 0x18; PORT_F(GP(char), b, 0x30) = p + 0x28; PORT_F(GP(char), b, 0xe4) = p + 0x38; }
