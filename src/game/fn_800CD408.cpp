#include "port/types.h"
extern "C" void fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800CD408(char* p) { if (!PORT_F(S32, p, 0x934)) { fn_8023B8C8(p, 0x1800, 1, 0, 0); fn_800B6808(p, 1); } }
