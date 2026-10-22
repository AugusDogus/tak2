#include "port/types.h"
extern "C" void fn_80182CE0(char* p, int v) { PORT_F(S32, p, 0x16c) = v; if (v) PORT_F(S32, p, 0x24) = 1; else PORT_F(S32, p, 0x24) = v; }
