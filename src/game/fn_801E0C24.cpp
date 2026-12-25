#include "port/types.h"
extern "C" { float ts_PopFloat(void* a, void*); float sqrtf(float x); void ts_PushFloat(void* a, void* b, float f); }
extern "C" void Math__Sqrt(void* a, void* b) { ts_PushFloat(a, b, sqrtf(ts_PopFloat(a, b))); }
