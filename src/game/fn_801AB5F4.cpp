#include "port/types.h"
extern "C" void* Memcpy(void*, const void*, unsigned long) asm("memcpy");
extern "C" int fn_801AB5F4(char* p, char* src) { Memcpy(PORT_F(GP(char), p, 0xa4) + 4, src, 0xe8); return 0xe8; }
