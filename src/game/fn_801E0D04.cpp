#include "port/types.h"
extern "C" { float ts_PopFloat(void* a, void*); float cosf(float x); void ts_PushFloat(void* a, void* b, float f); }
extern "C" void Math__Cos(void* a, void* b) { ts_PushFloat(a, b, cosf(ts_PopFloat(a, b))); }
