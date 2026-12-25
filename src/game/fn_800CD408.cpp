#include "port/types.h"
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800CD408(char* p) { if (!PORT_F(S32, p, 0x934)) { CActor_StartAnimation(p, 0x1800, 1, 0, 0); fn_800B6808(p, 1); } }
