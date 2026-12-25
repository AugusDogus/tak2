#include "port/types.h"
extern "C" { void ts_PushInt(void* a, int b, int c); }
extern "C" void Dinky_ShouldRestartWhenOver(void* a, int b) { ts_PushInt(a, b, 0); }
