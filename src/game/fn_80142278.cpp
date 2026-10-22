#include "port/types.h"
extern "C" void fn_80130734(char*);
extern "C" void fn_80142278(char* p) { fn_80130734(PORT_F(GP(char), p, 0xf0)); PORT_F(U32, p, 0x134) &= ~4; }
