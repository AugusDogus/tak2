#include "port/types.h"
extern "C" void fn_801609F4(char* p) { char* b = PORT_F(GP(char), p, 0) + 0x22c; char* c = PORT_F(GP(char), p, 0xf0) + 0x128; PORT_F(F32, p, 0x1e8) = PORT_F(F32, b, 0xa8) / PORT_F(F32, c, 0x4e8); PORT_F(F32, p, 0x1ec) = PORT_F(F32, b, 0xa8) / PORT_F(F32, c, 0x4ec); }
