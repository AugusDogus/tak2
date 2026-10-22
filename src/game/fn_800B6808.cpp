#include "port/types.h"
extern "C" void fn_800B6808(char* p, int v) { int cur = PORT_F(S32, p, 0x934); if (v == cur) return; if (v == 0) { cur = -1; PORT_F(S32, p, 0x938) = cur; } PORT_F(S32, p, 0x934) = v; PORT_F(S32, p, 0x93c) = cur; }
