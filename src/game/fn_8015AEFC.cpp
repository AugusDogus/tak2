#include "port/types.h"
extern "C" void* Memset(void*, int, unsigned long) asm("memset");
extern "C" void fn_8015AEFC(char* p) { int zero = 0; char* b = p + 8;
PORT_F(GP(char), b, 0xe4) = p + 0xf4; PORT_F(GP(char), b, 0x3c) = p + 0x110; PORT_F(GP(char), b, 0x48) = p + 0x110;
PORT_F(S32, p, 0x120) = zero; Memset(p + 0x148, 0, 0x380); PORT_F(S32, p, 0x4c8) = zero; PORT_F(S32, p, 0x140) = zero; }
