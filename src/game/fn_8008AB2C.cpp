#include "port/types.h"
extern "C" void fn_8008AB2C(char* p, int v) { int f = 0; if (v != -1) { f = 1; PORT_F(S32, p, 0x750) = v; } PORT_F(S32, p, 0x740) = f; PORT_F(U32, p, 0x10) &= ~0x400; }
