#include "port/types.h"
extern "C" void fn_8017CF48(char* p, unsigned k) { switch ((unsigned)(U16)k) { case 0x111: PORT_F(S32, p, 0x160) = 1; break; case 0x131: PORT_F(S32, p, 0x160) = 0; break; case 0x110: PORT_F(S32, p, 0x15c) = 1; break; case 0x130: PORT_F(S32, p, 0x15c) = 0; break; } }
