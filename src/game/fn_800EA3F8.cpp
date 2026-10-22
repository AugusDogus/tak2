#include "port/types.h"
extern "C" void fn_800EA3F8(char* p, int v) { if (v == PORT_F(S32, p, 0xc8)) { PORT_F(S32, p, 0xc4) = 0; PORT_F(S32, p, 0xc8) = 0; PORT_F(S32, p, 0x138) = -1; } if (v == PORT_F(S32, p, 0xc0)) { PORT_F(S32, p, 0xbc) = 0; PORT_F(S32, p, 0xc0) = 0; } }
