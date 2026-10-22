#include "port/types.h"
extern "C" void fn_80093B04(char* p, int v) { if (v) PORT_F(S32, p, 0x77c) = 1; else PORT_F(S32, p, 0x77c) = v; }
