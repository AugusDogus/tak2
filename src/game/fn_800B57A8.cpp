#include "port/types.h"
extern "C" void fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800B57A8(char* p, int f) { if (f) return; switch (PORT_F(S32, p, 0x824)) { case 0: case 2: fn_8023B8C8(p, 0x100, 0, 0, 0); break; case 3: fn_8023B8C8(p, 0x100, 0, 0, 0); break; } }
