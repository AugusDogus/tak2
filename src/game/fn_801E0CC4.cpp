#include "port/types.h"
extern "C" { float ts_PopFloat(void* a, void*); float sinf(float x); void ts_PushFloat(void* a, void* b, float f); }
extern "C" void Math__Sin(void* a, void* b) { ts_PushFloat(a, b, sinf(ts_PopFloat(a, b))); }
