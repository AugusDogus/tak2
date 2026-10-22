#include "port/types.h"
extern "C" void fn_800FC4D8(char* p, unsigned m) { unsigned v = PORT_F(U32, p, 0x14) & ~m; PORT_F(U32, p, 0x14) = v; if (m & 0x800) PORT_F(U32, p, 0x14) = v | 0x1000; }
