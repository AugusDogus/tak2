#include "port/types.h"
extern "C" { void* ts_PopInt(void*, void*); int fn_800B653C(void*); void ts_PushInt(void*, void*, int); }
extern "C" void Animal__GetEnemyGroupCount(void* a, void* b) { ts_PushInt(a, b, fn_800B653C(ts_PopInt(a, b))); }
