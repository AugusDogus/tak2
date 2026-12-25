#include "port/types.h"
extern "C" { int fn_800E1A1C(void*); void ts_PushInt(void*, void*, int); }
extern "C" void RR2_GetWoodyCount(void* a, void* b) { ts_PushInt(a, b, fn_800E1A1C(a)); }
