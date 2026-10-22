#include "port/types.h"
extern "C" void fn_80209A9C(char*, float);
extern "C" void fn_800AC8A8(char*, float);
extern "C" void fn_800AC714(char* p, float dt) { fn_80209A9C(p, dt); if (PORT_F(S32, p, 0x250)) fn_800AC8A8(p, dt); }
