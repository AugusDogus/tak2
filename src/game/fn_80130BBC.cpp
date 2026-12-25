#include "port/types.h"
extern "C" GP(char) gWorld;
extern "C" void fn_8006871C(char*, int);
extern "C" void fn_80130BBC(void) { fn_8006871C(gWorld, 1); }
