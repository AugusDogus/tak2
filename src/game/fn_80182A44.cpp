#include "port/types.h"
extern "C" void fn_800DB1B8(char*, float);
extern "C" void fn_80166E80(char*);
extern "C" void fn_80182A44(char* p, float dt) { fn_800DB1B8(p + 8, dt); fn_80166E80(p); }
